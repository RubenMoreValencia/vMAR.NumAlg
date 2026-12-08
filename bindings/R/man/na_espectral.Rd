\name{na_espectral}
\alias{na_eigh}
\alias{na_svd}
\alias{na_rank}
\alias{na_pinv}
\alias{na_lstsq}
\alias{na_project}
\alias{na_basis}
\alias{na_tikhonov}
\title{Álgebra espectral y regularización}
\usage{
na_eigh(motor, A, rotation_rtol = 8*2^-53, max_sweeps = 100L)
na_svd(motor, A, rotation_rtol = 8*2^-53, max_sweeps = 100L)
na_rank(motor, sigma, atol = 0, rtol = 1e-14)
na_pinv(motor, factor, atol = 0, rtol = 1e-14)
na_lstsq(motor, factor, B, atol = 0, rtol = 1e-14)
na_project(motor, factor, B, espacio = "column", atol = 0, rtol = 1e-14)
na_basis(motor, factor, espacio = "column", atol = 0, rtol = 1e-14)
na_tikhonov(motor, factor, B, lambda)
}
\arguments{
  \item{motor}{Motor obtenido con na_abrir.}
  \item{A}{Matriz numérica (simétrica para autovalores).}
  \item{sigma}{Vector de valores singulares no negativos en orden descendente.}
  \item{factor}{Factores económicos devueltos por na_svd.}
  \item{B}{Matriz o vector RHS.}
  \item{atol,rtol}{Tolerancias de política de rango.}
  \item{rotation_rtol,max_sweeps}{Configuración del algoritmo iterativo.}
  \item{espacio}{column, row, left_null o right_null.}
  \item{lambda}{Parámetro positivo de regularización Tikhonov.}
}
\description{
Operaciones del bloque C de NumAlg. La SVD es económica, con V transpuesta. Las políticas de rango son explícitas y no certifican rango algebraico. Las bases son matrices ambiente completas, con columnas inactivas en cero. Los diagnósticos conservan máscaras de disponibilidad; un cero en un campo no disponible no constituye una medición. Tikhonov exige lambda positiva.
}
\value{
Listas de factores y diagnósticos, rango y umbral, o matrices de salida.
}
