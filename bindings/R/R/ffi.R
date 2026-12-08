#' Abrir una biblioteca NumAlg instalada
#'
#' Abre explícitamente la biblioteca compartida C23 y verifica el protocolo FFI
#' candidato 1.0.0. No busca otras bibliotecas ni implementa algoritmos en R.
#' El objeto conserva los símbolos nativos mientras dure la sesión.
#' @param biblioteca Ruta al archivo .dylib o .so instalado. Por defecto se lee
#'   `VMAR_NUMALG_LIBRARY_PATH`.
#' @return Objeto `vmar_numalg_engine` con símbolos nativos y ruta.
#' @export
#' @examples
#' if (nzchar(Sys.getenv("VMAR_NUMALG_LIBRARY_PATH"))) {
#'   motor <- na_abrir()
#'   na_dot(motor, c(1e16, 1, -1e16), rep(1, 3))
#' }
na_abrir <- function(biblioteca = Sys.getenv("VMAR_NUMALG_LIBRARY_PATH")) {
    if (length(biblioteca) != 1L || is.na(biblioteca) || !nzchar(biblioteca))
        stop("Especifique VMAR_NUMALG_LIBRARY_PATH o biblioteca.", call. = FALSE)
    ruta <- normalizePath(biblioteca, mustWork = TRUE)
    if (dir.exists(ruta)) stop("Se requiere un archivo de biblioteca.", call. = FALSE)
    # Reuse an already loaded exact path; do not unload while any object is alive.
    dll <- NULL
    for (item in getLoadedDLLs()) {
        if (identical(item[["path"]], ruta)) { dll <- item; break }
    }
    if (is.null(dll)) dll <- dyn.load(ruta, local = TRUE, now = TRUE)
    simbolo <- function(nombre) getNativeSymbolInfo(nombre, PACKAGE = dll)$address
    abi <- .C(simbolo("vmar_na_ffi_abi_v1"), abi = integer(1L))$abi
    if (!identical(abi, 10000L)) stop("ABI FFI incompatible.", call. = FALSE)
    structure(list(ruta = ruta, dll = dll,
                   layout = simbolo("vmar_na_ffi_layout_v1"),
                   run = simbolo("vmar_na_ffi_run_v1"), abi = abi),
              class = "vmar_numalg_engine")
}
.estados <- c("OK", "ERR_ARGUMENT", "ERR_DIMENSION", "ERR_CAPACITY", "ERR_ALIAS",
    "ERR_WORKSPACE", "ERR_NONFINITE", "ERR_RANGE", "ERR_ENV", "ERR_ZERO_PIVOT",
    "ERR_NOT_SYMMETRIC", "ERR_NOT_POSDEF", "ERR_RANK_POLICY", "ERR_NUMERICAL",
    "ERR_NO_CONVERGENCE", "ERR_ALLOC", "ERR_LIMIT")
.fallo <- function(codigo, operacion) {
    estado <- if (codigo >= 0L && codigo < length(.estados)) .estados[codigo + 1L] else as.character(codigo)
    stop(structure(list(message = paste0(operacion, ": ", estado), call = NULL,
        codigo = codigo, operacion = operacion), class = c("vmar_numalg_error", "error", "condition")))
}
.i32 <- function(x) {
    if (!is.numeric(x) || length(x) != 1L || !is.finite(x) || x != trunc(x) ||
        x < -.Machine$integer.max || x > .Machine$integer.max)
        stop("Se requiere entero representable en int32.", call. = FALSE)
    as.integer(x)
}
.espacio <- function(x) {
    if (is.character(x)) {
        if (length(x) != 1L || is.na(x)) stop("Espacio inv\u00e1lido.", call. = FALSE)
        x <- match(x, c("column", "row", "left_null", "right_null")) - 1L
    }
    .i32(x)
}
.solicitud <- function(operacion, m, n, p, espacio) {
    if (is.character(operacion)) {
        if (length(operacion) != 1L || is.na(operacion) || !operacion %in% names(.operaciones))
            stop("Operaci\u00f3n FFI desconocida.", call. = FALSE)
        op <- unname(.operaciones[operacion])
    } else op <- .i32(operacion)
    c(op, .i32(m), .i32(n), .i32(p), .espacio(espacio))
}
#' Contrato de buffers planos FFI v1
#'
#' Consulta tamaños o ejecuta cualquiera de los 44 identificadores de operación.
#' Matrices planas en orden por filas; permutaciones base cero; tamaños exactos
#' en elementos double. Los errores nativos tienen clase `vmar_numalg_error` y
#' campo `codigo`. El límite de payload nativo es 256 MiB; R puede necesitar copias
#' adicionales. Consulte docs/FFI_OPERATIONS.csv y docs/FFI_V1.md del proyecto.
#' @param motor Objeto obtenido con `na_abrir()`.
#' @param operacion Nombre o identificador numérico de la operación FFI.
#' @param m,n,p Dimensiones positivas de la solicitud.
#' @param espacio Nombre de espacio fundamental o índice 0 a 3.
#' @param a,b,c,d,e Buffers planos de entrada, en orden por filas.
#' @param parametros Parámetros escalares de la operación.
#' @return `na_layout` devuelve siete tamaños; `na_ejecutar` devuelve el vector
#'   plano confirmado. `na_operaciones` devuelve el catálogo de identificadores.
#' @name na_ffi
#' @export
na_layout <- function(motor, operacion, m, n = 1L, p = 1L, espacio = 0L) {
    stopifnot(inherits(motor, "vmar_numalg_engine"))
    r <- .solicitud(operacion, m, n, p, espacio)
    z <- .C(motor$layout, r, sizes = integer(7L), status = integer(1L))
    if (z$status != 0L) .fallo(z$status, operacion)
    z$sizes
}
#' @rdname na_ffi
#' @export
na_ejecutar <- function(motor, operacion, m, n = 1L, p = 1L,
                        a = numeric(), b = numeric(), c = numeric(),
                        d = numeric(), e = numeric(), parametros = numeric(), espacio = 0L) {
    r <- .solicitud(operacion, m, n, p, espacio)
    z <- na_layout(motor, operacion, m, n, p, espacio)
    entradas <- list(a, b, c, d, e, parametros)
    for (j in seq_along(entradas)) {
        v <- entradas[[j]]
        if (!is.numeric(v) || is.complex(v) || length(v) != z[j])
            stop(paste0("Longitud o tipo de buffer inv\u00e1lido: ", j, "; esperado ", z[j]), call. = FALSE)
        entradas[[j]] <- as.double(v)
    }
    # NAOK is required because the native contract may ignore inactive triangle
    # and unit diagonal slots. The C23 engine validates active entries itself.
    res <- .C(motor$run, r, z,
        entradas[[1L]], entradas[[2L]], entradas[[3L]], entradas[[4L]],
        entradas[[5L]], entradas[[6L]], out = double(z[7L]), status = integer(1L),
        NAOK = TRUE)
    if (res$status != 0L) .fallo(res$status, operacion)
    res$out
}
#' @rdname na_ffi
#' @export
na_operaciones <- function() .operaciones
