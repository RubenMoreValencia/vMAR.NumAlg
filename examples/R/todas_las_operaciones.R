# Demostracion de las 44 operaciones de vMAR.NumAlg 1.0.0.
# Instalar vmar.numalg y configurar VMAR_NUMALG_LIBRARY_PATH.
library(vmar.numalg)
motor <- na_abrir()
resultados <- list()
mostrar <- function(nombre, resultado) {
    resultados[[nombre]] <<- resultado
    cat("\n", nombre, "\n", sep = "")
    print(resultado)
    invisible(resultado)
}
mat <- function(x, filas, columnas) matrix(x, filas, columnas, byrow = TRUE)
x <- c(3, -4); y <- c(1, 2)
A <- mat(1:6, 2, 3)
B <- mat(c(1, 2, 0, 1, -1, 0), 3, 2)
T <- mat(c(2, 0, 1, 3), 2, 2)
P <- mat(c(0, 2, 1, 3), 2, 2)
D <- mat(c(1, 0, 1, 1, 1, 2), 3, 2)
S <- mat(c(4, 2, 2, 3), 2, 2)
H <- mat(c(4, 1, 1, 3), 2, 2)
J <- mat(c(1, 1, 0, 0, 0, 2), 2, 3)
K <- na_lu(motor, H)
U <- na_svd(motor, diag(c(1, 0.01, 0.0001)))

# Bloque A
mostrar("workspace_required", na_workspace_required(motor, 2, 3))
mostrar("dot", na_dot(motor, c(1e16, 1, -1e16), rep(1, 3)))
mostrar("norm_l1", na_norm_l1(motor, x))
mostrar("norm_l2", na_norm_l2(motor, x))
mostrar("norm_linf", na_norm_linf(motor, x))
mostrar("distance_l2", na_distance_l2(motor, c(1, 2), c(4, 6)))
mostrar("copy_vec", na_copy_vec(motor, x))
mostrar("scale_vec", na_scale_vec(motor, 2, x))
mostrar("add_vec", na_add_vec(motor, x, y))
mostrar("sub_vec", na_sub_vec(motor, x, y))
mostrar("axpy", na_axpy(motor, 2, x, y))
mostrar("norm_frobenius", na_norm_frobenius(motor, A))
mostrar("copy_mat", na_copy_mat(motor, A))
mostrar("transpose", na_transpose(motor, A))
mostrar("scale_mat", na_scale_mat(motor, 2, A))
mostrar("add_mat", na_add_mat(motor, A, A))
mostrar("sub_mat", na_sub_mat(motor, A, A))
mostrar("outer", na_outer(motor, c(1, 2), c(3, 4, 5)))
mostrar("gemv", na_gemv(motor, A, c(2, 0, -1)))
mostrar("gemm", na_gemm(motor, A, B))

# Bloque B
mostrar("linear_workspace_required", na_linear_workspace_required(motor, 2, 3, 2))
mostrar("tri_solve", na_tri_solve(motor, T, c(4, 8)))
F <- mostrar("lu", na_lu(motor, P))
mostrar("lu_solve", na_lu_solve(motor, F, c(4, 7)))
G <- mostrar("qrcp", na_qrcp(motor, D))
mostrar("qr_form_q", na_qr_form_q(motor, G))
mostrar("qr_rank", na_qr_rank(motor, G))
L <- mostrar("cholesky", na_cholesky(motor, S))
mostrar("cholesky_solve", na_cholesky_solve(motor, L, c(8, 8)))
mostrar("qr_lstsq", na_qr_lstsq(motor, G, c(1, 2, 2)))
mostrar("qr_project", na_qr_project(motor, G, c(1, 2, 2)))
mostrar("lu_logdet", na_lu_logdet(motor, F))
mostrar("lu_rcond_inf", na_lu_rcond_inf(motor, P, F))
mostrar("solution_quality", na_solution_quality(motor, P, c(1, 2), c(4, 7)))
mostrar("lu_refine", na_lu_refine(motor, H, K, c(6, 7), c(0, 0)))

# Bloque C
mostrar("spectral_workspace_required", na_spectral_workspace_required(motor, 2, 3, 2))
mostrar("eigh", na_eigh(motor, mat(c(4, 3, 3, 10), 2, 2)))
V <- mostrar("svd", na_svd(motor, J))
mostrar("rank", na_rank(motor, c(1, 1e-8, 1e-12), atol=1e-10, rtol=0))
mostrar("pinv", na_pinv(motor, V))
mostrar("lstsq", na_lstsq(motor, V, c(2, 4)))
mostrar("project", na_project(motor, V, c(1, -1, 0), espacio="right_null"))
mostrar("basis", na_basis(motor, V, espacio="right_null"))
mostrar("tikhonov", na_tikhonov(motor, U, c(1, 0.01, 0.0011), 0.001))

stopifnot(setequal(names(resultados), names(na_operaciones())),
          length(resultados) == 44L,
          resultados$dot == 1, resultados$norm_l2 == 5,
          isTRUE(all.equal(resultados$gemm, mat(c(-2, 4, -2, 13), 2, 2))),
          resultados$rank$rank == 2L,
          isTRUE(all.equal(resultados$lstsq, matrix(c(1, 1, 2), ncol = 1), tolerance = 1e-12)),
          resultados$lu_refine$quality$eta_inf == 0)
cat("\n44/44 operaciones ejecutadas; verificaciones de ejemplo PASS.\n")
