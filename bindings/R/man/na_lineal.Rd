\name{na_lineal}
\alias{na_tri_solve}
\alias{na_lu}
\alias{na_lu_solve}
\alias{na_solve}
\alias{na_qrcp}
\alias{na_qr_form_q}
\alias{na_qr_rank}
\alias{na_cholesky}
\alias{na_cholesky_solve}
\alias{na_qr_lstsq}
\alias{na_qr_project}
\alias{na_lu_logdet}
\alias{na_lu_rcond_inf}
\alias{na_solution_quality}
\alias{na_lu_refine}
\title{Resolución lineal, factorización y diagnóstico}
\usage{
na_tri_solve(motor, T, B, triangulo = 0L, unitaria = FALSE, transpuesta = FALSE)
na_lu(motor, A)
na_lu_solve(motor, factor, B)
na_solve(motor, A, B)
na_qrcp(motor, A)
na_qr_form_q(motor, factor)
na_qr_rank(motor, factor, atol = 0, rtol = 1e-14)
na_cholesky(motor, A)
na_cholesky_solve(motor, L, B)
na_qr_lstsq(motor, factor, B, atol = 0, rtol = 1e-14)
na_qr_project(motor, factor, B, atol = 0, rtol = 1e-14)
na_lu_logdet(motor, factor)
na_lu_rcond_inf(motor, A, factor)
na_solution_quality(motor, A, x, b)
na_lu_refine(motor, A, factor, b, inicial, eta_target = 0, rcond_warn = 0, max_iterations = 8L)
}
\arguments{
  \item{motor}{Motor obtenido con na_abrir.}
  \item{A,T,L}{Matrices numéricas (general, triangular, factor Cholesky).}
  \item{B}{Matriz o vector de términos independientes.}
  \item{b,x,inicial}{Vectores de términos independientes o soluciones.}
  \item{factor}{Lista de factores obtenida mediante na_lu o na_qrcp.}
  \item{triangulo}{0 inferior, 1 superior.}
  \item{unitaria,transpuesta}{Indicadores lógicos escalares.}
  \item{atol,rtol}{Tolerancias de política de rango.}
  \item{eta_target,rcond_warn,max_iterations}{Configuración de refinamiento.}
}
\description{
Algoritmos de B de NumAlg. Factores compactos reutilizables; permutaciones de las funciones de alto nivel de R son base uno. Los factores deben provenir de la matriz y configuración correspondientes; no se autentican. Las funciones que resuelven RHS devuelven matrices, incluso con un vector.
}
\value{
Factores como listas, diagnósticos nombrados, o matrices de soluciones. Los campos available y warnings son máscaras numéricas del contrato C23.
}
