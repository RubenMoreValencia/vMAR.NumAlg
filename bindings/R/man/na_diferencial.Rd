\name{na_diferencial}
\alias{na_diferencial}
\title{Extensión diferencial nativa de NumAlg 1.2}
\usage{na_diferencial(motor)}
\arguments{\item{motor}{Motor de \code{na_abrir} con extensión NA-AD-01.}}
\value{Lista de funciones \code{layout}, \code{raw}, \code{unary}, \code{binary}, \code{gemm}, \code{solve}, \code{qr}.}
\description{Primitivas de primer orden con varias tangentes, productos y resolución duales, y QR sin pivoteo. Los buffers usan planos contiguos en orden por filas. No diferencia código R arbitrario.}
