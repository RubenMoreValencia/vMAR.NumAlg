.calidad_espectral <- function(x) {
    names(x) <- c("sweeps","reconstruction","orthogonality_left", "orthogonality_right",
        "residual_left","residual_right","available","warnings")
    as.list(x)
}
.factores_svd <- function(factor) {
    U <- .matriz(factor$u); Vt <- .matriz(factor$vt); s <- .vector(factor$sigma)
    m <- nrow(U); n <- ncol(Vt); k <- min(m,n); .forma(c(ncol(U),nrow(Vt),length(s)), rep(k,3L))
    list(m = m,n = n,u = .plano(U),s = s,v = .plano(Vt))
}
#' Álgebra espectral y regularización
#'
#' Operaciones del bloque C de NumAlg. La SVD es económica, con V transpuesta.
#' Las políticas de rango son explícitas y no certifican rango algebraico.
#' Las bases son matrices ambiente completas, con columnas inactivas en cero.
#' Los diagnósticos conservan máscaras de disponibilidad; un cero en un campo
#' no disponible no constituye una medición. Tikhonov exige lambda positiva.
#' @param motor Motor obtenido con `na_abrir`.
#' @param A Matriz numérica (simétrica para autovalores).
#' @param sigma Vector de valores singulares no negativos en orden descendente.
#' @param factor Factores económicos devueltos por `na_svd`.
#' @param B Matriz o vector RHS.
#' @param atol,rtol Tolerancias de política de rango.
#' @param rotation_rtol,max_sweeps Configuración del algoritmo iterativo.
#' @param espacio `column`, `row`, `left_null` o `right_null`.
#' @param lambda Parámetro positivo de regularización Tikhonov.
#' @return Listas de factores y diagnósticos, rango y umbral, o matrices de salida.
#' @name na_espectral
#' @export
na_eigh <- function(motor, A, rotation_rtol = 8*2^-53, max_sweeps = 100L) {
    A <- .matriz(A); m <- nrow(A); n <- ncol(A)
    o <- na_ejecutar(motor, "eigh", m, n, a = .plano(A), parametros = c(rotation_rtol,.i32(max_sweeps)))
    list(values = .parte(o,0L,m), q = .despliega(.parte(o,m,m*n),m,n), quality = .calidad_espectral(.parte(o,m+m*n,8L)))
}
#' @rdname na_espectral
#' @export
na_svd <- function(motor, A, rotation_rtol = 8*2^-53, max_sweeps = 100L) {
    A <- .matriz(A); m <- nrow(A); n <- ncol(A); k <- min(m,n)
    o <- na_ejecutar(motor, "svd", m, n, a = .plano(A), parametros = c(rotation_rtol,.i32(max_sweeps)))
    list(u = .despliega(.parte(o,0L,m*k),m,k), sigma = .parte(o,m*k,k),
         vt = .despliega(.parte(o,m*k+k,k*n),k,n), quality = .calidad_espectral(.parte(o,m*k+k+k*n,8L)))
}
#' @rdname na_espectral
#' @export
na_rank <- function(motor, sigma, atol = 0, rtol = 1e-14) {
    sigma <- .vector(sigma); .rango(na_ejecutar(motor, "rank", length(sigma), a = sigma, parametros = c(atol,rtol)))
}
#' @rdname na_espectral
#' @export
na_pinv <- function(motor, factor, atol = 0, rtol = 1e-14) {
    f <- .factores_svd(factor)
    .despliega(na_ejecutar(motor, "pinv", f$m, f$n, a = f$u, b = f$s, c = f$v, parametros = c(atol,rtol)), f$n, f$m)
}
#' @rdname na_espectral
#' @export
na_lstsq <- function(motor, factor, B, atol = 0, rtol = 1e-14) {
    f <- .factores_svd(factor); B <- .rhs(B); .forma(nrow(B),f$m)
    .despliega(na_ejecutar(motor, "lstsq", f$m, f$n, ncol(B), a = f$u, b = f$s, c = f$v, d = .plano(B), parametros = c(atol,rtol)), f$n,ncol(B))
}
#' @rdname na_espectral
#' @export
na_project <- function(motor, factor, B, espacio = "column", atol = 0, rtol = 1e-14) {
    f <- .factores_svd(factor); B <- .rhs(B); h <- if (.espacio(espacio) %in% c(0L,2L)) f$m else f$n; .forma(nrow(B),h)
    .despliega(na_ejecutar(motor, "project", f$m, f$n, ncol(B), a = f$u, b = f$s, c = f$v, d = .plano(B), parametros = c(atol,rtol), espacio = espacio), h,ncol(B))
}
#' @rdname na_espectral
#' @export
na_basis <- function(motor, factor, espacio = "column", atol = 0, rtol = 1e-14) {
    f <- .factores_svd(factor); h <- if (.espacio(espacio) %in% c(0L,2L)) f$m else f$n
    .despliega(na_ejecutar(motor, "basis", f$m, f$n, a = f$u, b = f$s, c = f$v, parametros = c(atol,rtol), espacio = espacio), h,h)
}
#' @rdname na_espectral
#' @export
na_tikhonov <- function(motor, factor, B, lambda) {
    f <- .factores_svd(factor); B <- .rhs(B); .forma(nrow(B),f$m)
    .despliega(na_ejecutar(motor, "tikhonov", f$m, f$n, ncol(B), a = f$u, b = f$s, c = f$v, d = .plano(B), parametros = lambda), f$n,ncol(B))
}
