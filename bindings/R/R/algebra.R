.vector <- function(x) {
    if (!is.numeric(x) || is.complex(x) || !is.null(dim(x)) || !length(x))
        stop("Vector num\u00e9rico no vac\u00edo requerido.", call. = FALSE)
    as.double(x)
}
.matriz <- function(x) {
    if (!is.matrix(x) || !is.numeric(x) || is.complex(x) || any(dim(x) < 1L))
        stop("Matriz num\u00e9rica de dimensiones positivas requerida.", call. = FALSE)
    x
}
.plano <- function(x) as.double(t(.matriz(x)))
.rhs <- function(x) if (is.matrix(x)) .matriz(x) else matrix(.vector(x), ncol = 1L)
.forma <- function(x, y) { if (!identical(as.integer(x), as.integer(y))) stop("Dimensiones incompatibles.", call. = FALSE) }
.despliega <- function(x, m, n) matrix(x, nrow = m, ncol = n, byrow = TRUE)
.parte <- function(x, desde, cantidad) x[seq.int(from = desde + 1L, length.out = cantidad)]
.vecop <- function(motor, op, x, y = NULL, parametros = numeric()) {
    x <- .vector(x)
    b <- if (is.null(y)) numeric() else .vector(y)
    if (!is.null(y)) .forma(length(x), length(b))
    na_ejecutar(motor, op, length(x), a = x, b = b, parametros = parametros)
}
.matop <- function(motor, op, A, B = NULL, parametros = numeric()) {
    A <- .matriz(A); m <- nrow(A); n <- ncol(A)
    if (!is.null(B)) { B <- .matriz(B); .forma(dim(A), dim(B)) }
    o <- na_ejecutar(motor, op, m, n, a = .plano(A),
                     b = if (is.null(B)) numeric() else .plano(B), parametros = parametros)
    if (op == "norm_frobenius") return(o[1L])
    if (op == "transpose") return(.despliega(o, n, m))
    .despliega(o, m, n)
}
#' Operaciones algebraicas propias
#'
#' Operaciones de A, con los contratos de precisión y finitud de NumAlg C23.
#' Los argumentos de matriz se convierten a orden por filas antes de llamar FFI.
#' @param motor Motor abierto mediante `na_abrir`.
#' @param x,y Vectores numéricos.
#' @param A,B Matrices numéricas.
#' @param alpha Escalar multiplicativo.
#' @param m,n,p Dimensiones positivas para consultar workspace.
#' @return Escalar, vector o matriz según la operación; las consultas de
#'   workspace devuelven número de doubles y, en B/C, de índices size_t.
#' @name na_algebra
#' @export
na_dot <- function(motor, x, y) .vecop(motor, "dot", x, y)[1L]
#' @rdname na_algebra
#' @export
na_norm_l1 <- function(motor, x) .vecop(motor, "norm_l1", x)[1L]
#' @rdname na_algebra
#' @export
na_norm_l2 <- function(motor, x) .vecop(motor, "norm_l2", x)[1L]
#' @rdname na_algebra
#' @export
na_norm_linf <- function(motor, x) .vecop(motor, "norm_linf", x)[1L]
#' @rdname na_algebra
#' @export
na_distance_l2 <- function(motor, x, y) .vecop(motor, "distance_l2", x, y)[1L]
#' @rdname na_algebra
#' @export
na_copy_vec <- function(motor, x) .vecop(motor, "copy_vec", x)
#' @rdname na_algebra
#' @export
na_scale_vec <- function(motor, alpha, x) .vecop(motor, "scale_vec", x, parametros = alpha)
#' @rdname na_algebra
#' @export
na_add_vec <- function(motor, x, y) .vecop(motor, "add_vec", x, y)
#' @rdname na_algebra
#' @export
na_sub_vec <- function(motor, x, y) .vecop(motor, "sub_vec", x, y)
#' @rdname na_algebra
#' @export
na_axpy <- function(motor, alpha, x, y) .vecop(motor, "axpy", x, y, alpha)
#' @rdname na_algebra
#' @export
na_norm_frobenius <- function(motor, A) .matop(motor, "norm_frobenius", A)
#' @rdname na_algebra
#' @export
na_copy_mat <- function(motor, A) .matop(motor, "copy_mat", A)
#' @rdname na_algebra
#' @export
na_transpose <- function(motor, A) .matop(motor, "transpose", A)
#' @rdname na_algebra
#' @export
na_scale_mat <- function(motor, alpha, A) .matop(motor, "scale_mat", A, parametros = alpha)
#' @rdname na_algebra
#' @export
na_add_mat <- function(motor, A, B) .matop(motor, "add_mat", A, B)
#' @rdname na_algebra
#' @export
na_sub_mat <- function(motor, A, B) .matop(motor, "sub_mat", A, B)
#' @rdname na_algebra
#' @export
na_outer <- function(motor, x, y) {
    x <- .vector(x); y <- .vector(y)
    .despliega(na_ejecutar(motor, "outer", length(x), length(y), a = x, b = y), length(x), length(y))
}
#' @rdname na_algebra
#' @export
na_gemv <- function(motor, A, x) {
    A <- .matriz(A); x <- .vector(x); .forma(ncol(A), length(x))
    na_ejecutar(motor, "gemv", nrow(A), ncol(A), a = .plano(A), b = x)
}
#' @rdname na_algebra
#' @export
na_gemm <- function(motor, A, B) {
    A <- .matriz(A); B <- .matriz(B); .forma(ncol(A), nrow(B))
    .despliega(na_ejecutar(motor, "gemm", nrow(A), ncol(A), ncol(B), a = .plano(A), b = .plano(B)), nrow(A), ncol(B))
}
#' @rdname na_algebra
#' @export
na_workspace_required <- function(motor, m, n) na_ejecutar(motor, "workspace_required", m, n)[1L]
#' @rdname na_algebra
#' @export
na_linear_workspace_required <- function(motor, m, n, p = 1L) na_ejecutar(motor, "linear_workspace_required", m, n, p)
#' @rdname na_algebra
#' @export
na_spectral_workspace_required <- function(motor, m, n, p = 1L) na_ejecutar(motor, "spectral_workspace_required", m, n, p)
