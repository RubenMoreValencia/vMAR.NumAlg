.calidad <- function(x) {
    names(x) <- c("eta_inf", "berr", "rcond_inf", "available", "warnings", "iterations")
    as.list(x)
}
.rango <- function(x) list(rank = as.integer(x[1L]), threshold = x[2L])
#' Resolución lineal, factorización y diagnóstico
#'
#' Algoritmos de B de NumAlg. Factores compactos reutilizables; permutaciones
#' de las funciones de alto nivel de R son base uno. Los factores deben
#' provenir de la matriz y configuración correspondientes; no se autentican.
#' Las funciones que resuelven RHS devuelven matrices, incluso con un vector.
#' @param motor Motor obtenido con `na_abrir`.
#' @param A,T,L Matrices numéricas (general, triangular, factor Cholesky).
#' @param B Matriz o vector de términos independientes.
#' @param b,x,inicial Vectores de términos independientes o soluciones.
#' @param factor Lista de factores obtenida mediante `na_lu` o `na_qrcp`.
#' @param triangulo 0 inferior, 1 superior.
#' @param unitaria,transpuesta Indicadores lógicos escalares.
#' @param atol,rtol Tolerancias de política de rango.
#' @param eta_target,rcond_warn,max_iterations Configuración de refinamiento.
#' @return Factores como listas, diagnósticos nombrados, o matrices de soluciones.
#'   Los campos available y warnings son máscaras numéricas del contrato C23.
#' @name na_lineal
#' @export
na_tri_solve <- function(motor, T, B, triangulo = 0L, unitaria = FALSE, transpuesta = FALSE) {
    T <- .matriz(T); B <- .rhs(B); m <- nrow(T); .forma(nrow(B), m)
    stopifnot(is.logical(unitaria), length(unitaria) == 1L, !is.na(unitaria),
              is.logical(transpuesta), length(transpuesta) == 1L, !is.na(transpuesta))
    .despliega(na_ejecutar(motor, "tri_solve", m, ncol(T), ncol(B), a = .plano(T), b = .plano(B),
        parametros = c(.i32(triangulo), as.integer(unitaria), as.integer(transpuesta))), m, ncol(B))
}
#' @rdname na_lineal
#' @export
na_lu <- function(motor, A) {
    A <- .matriz(A); m <- nrow(A); n <- ncol(A); o <- na_ejecutar(motor, "lu", m, n, a = .plano(A))
    list(lu = .despliega(.parte(o, 0L, m*n), m, n), perm = as.integer(.parte(o, m*n, m)) + 1L)
}
#' @rdname na_lineal
#' @export
na_lu_solve <- function(motor, factor, B) {
    F <- .matriz(factor$lu); B <- .rhs(B); m <- nrow(F); .forma(nrow(B), m)
    .despliega(na_ejecutar(motor, "lu_solve", m, ncol(F), ncol(B), a = .plano(F), b = factor$perm - 1, c = .plano(B)), m, ncol(B))
}
#' @rdname na_lineal
#' @export
na_solve <- function(motor, A, B) na_lu_solve(motor, na_lu(motor, A), B)
#' @rdname na_lineal
#' @export
na_qrcp <- function(motor, A) {
    A <- .matriz(A); m <- nrow(A); n <- ncol(A); k <- min(m,n); o <- na_ejecutar(motor, "qrcp", m, n, a = .plano(A))
    list(qr = .despliega(.parte(o, 0L, m*n), m, n), tau = .parte(o, m*n, k), perm = as.integer(.parte(o, m*n+k, n)) + 1L)
}
#' @rdname na_lineal
#' @export
na_qr_form_q <- function(motor, factor) {
    F <- .matriz(factor$qr); m <- nrow(F); n <- ncol(F)
    .despliega(na_ejecutar(motor, "qr_form_q", m, n, a = .plano(F), b = factor$tau), m, min(m,n))
}
#' @rdname na_lineal
#' @export
na_qr_rank <- function(motor, factor, atol = 0, rtol = 1e-14) {
    F <- .matriz(factor$qr)
    .rango(na_ejecutar(motor, "qr_rank", nrow(F), ncol(F), a = .plano(F), parametros = c(atol,rtol)))
}
#' @rdname na_lineal
#' @export
na_cholesky <- function(motor, A) .matop(motor, "cholesky", A)
#' @rdname na_lineal
#' @export
na_cholesky_solve <- function(motor, L, B) {
    L <- .matriz(L); B <- .rhs(B); m <- nrow(L); .forma(nrow(B),m)
    .despliega(na_ejecutar(motor, "cholesky_solve", m, ncol(L), ncol(B), a = .plano(L), b = .plano(B)), m, ncol(B))
}
#' @rdname na_lineal
#' @export
na_qr_lstsq <- function(motor, factor, B, atol = 0, rtol = 1e-14) {
    F <- .matriz(factor$qr); B <- .rhs(B); m <- nrow(F); n <- ncol(F); .forma(nrow(B),m)
    .despliega(na_ejecutar(motor, "qr_lstsq", m, n, ncol(B), a = .plano(F), b = factor$tau,
        c = factor$perm - 1, d = .plano(B), parametros = c(atol,rtol)), n, ncol(B))
}
#' @rdname na_lineal
#' @export
na_qr_project <- function(motor, factor, B, atol = 0, rtol = 1e-14) {
    F <- .matriz(factor$qr); B <- .rhs(B); m <- nrow(F); .forma(nrow(B),m)
    .despliega(na_ejecutar(motor, "qr_project", m, ncol(F), ncol(B), a = .plano(F), b = factor$tau,
        c = .plano(B), parametros = c(atol,rtol)), m, ncol(B))
}
#' @rdname na_lineal
#' @export
na_lu_logdet <- function(motor, factor) {
    F <- .matriz(factor$lu); o <- na_ejecutar(motor, "lu_logdet", nrow(F), ncol(F), a = .plano(F), b = factor$perm - 1)
    list(sign = as.integer(o[1L]), logabs = o[2L])
}
#' @rdname na_lineal
#' @export
na_lu_rcond_inf <- function(motor, A, factor) {
    A <- .matriz(A); F <- .matriz(factor$lu); .forma(dim(A),dim(F))
    na_ejecutar(motor, "lu_rcond_inf", nrow(A), ncol(A), a = .plano(A), b = .plano(F), c = factor$perm - 1)[1L]
}
#' @rdname na_lineal
#' @export
na_solution_quality <- function(motor, A, x, b) {
    A <- .matriz(A); .calidad(na_ejecutar(motor, "solution_quality", nrow(A), ncol(A), a = .plano(A), b = .vector(x), c = .vector(b)))
}
#' @rdname na_lineal
#' @export
na_lu_refine <- function(motor, A, factor, b, inicial, eta_target = 0, rcond_warn = 0, max_iterations = 8L) {
    A <- .matriz(A); F <- .matriz(factor$lu); .forma(dim(A), dim(F)); m <- nrow(A)
    o <- na_ejecutar(motor, "lu_refine", m, ncol(A), a = .plano(A), b = .plano(F), c = factor$perm - 1,
        d = .vector(b), e = .vector(inicial), parametros = c(eta_target,rcond_warn,.i32(max_iterations)))
    list(x = .parte(o, 0L, m), quality = .calidad(.parte(o, m, 6L)))
}
