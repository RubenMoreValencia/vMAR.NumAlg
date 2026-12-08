\name{na_algebra}
\alias{na_dot}
\alias{na_norm_l1}
\alias{na_norm_l2}
\alias{na_norm_linf}
\alias{na_distance_l2}
\alias{na_copy_vec}
\alias{na_scale_vec}
\alias{na_add_vec}
\alias{na_sub_vec}
\alias{na_axpy}
\alias{na_norm_frobenius}
\alias{na_copy_mat}
\alias{na_transpose}
\alias{na_scale_mat}
\alias{na_add_mat}
\alias{na_sub_mat}
\alias{na_outer}
\alias{na_gemv}
\alias{na_gemm}
\alias{na_workspace_required}
\alias{na_linear_workspace_required}
\alias{na_spectral_workspace_required}
\title{Operaciones algebraicas propias}
\usage{
na_dot(motor, x, y)
na_norm_l1(motor, x)
na_norm_l2(motor, x)
na_norm_linf(motor, x)
na_distance_l2(motor, x, y)
na_copy_vec(motor, x)
na_scale_vec(motor, alpha, x)
na_add_vec(motor, x, y)
na_sub_vec(motor, x, y)
na_axpy(motor, alpha, x, y)
na_norm_frobenius(motor, A)
na_copy_mat(motor, A)
na_transpose(motor, A)
na_scale_mat(motor, alpha, A)
na_add_mat(motor, A, B)
na_sub_mat(motor, A, B)
na_outer(motor, x, y)
na_gemv(motor, A, x)
na_gemm(motor, A, B)
na_workspace_required(motor, m, n)
na_linear_workspace_required(motor, m, n, p = 1L)
na_spectral_workspace_required(motor, m, n, p = 1L)
}
\arguments{
  \item{motor}{Motor abierto mediante na_abrir.}
  \item{x,y}{Vectores numéricos.}
  \item{A,B}{Matrices numéricas.}
  \item{alpha}{Escalar multiplicativo.}
  \item{m,n,p}{Dimensiones positivas para consultar workspace.}
}
\description{
Operaciones de A, con los contratos de precisión y finitud de NumAlg C23. Los argumentos de matriz se convierten a orden por filas antes de llamar FFI.
}
\value{
Escalar, vector o matriz según la operación; las consultas de workspace devuelven número de doubles y, en B/C, de índices size_t.
}
