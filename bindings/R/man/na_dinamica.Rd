\name{na_dinamica}
\alias{na_dinamica}
\title{Álgebra matricial para sistemas dinámicos}
\usage{
na_dinamica(motor, operacion, A, B = NULL, C = NULL,
            Q = NULL, R = NULL, iteraciones = 4096L)
}
\arguments{
\item{motor}{Motor abierto con na_abrir().}
\item{operacion}{schur, expm, sylc, syld, lyapc, lyapd, care o dare.}
\item{A}{Matriz cuadrada real.}
\item{B}{Matriz derecha o de entradas.}
\item{C}{Término independiente.}
\item{Q, R}{Pesos del estado y de la entrada.}
\item{iteraciones}{Presupuesto por proceso.}
}
\description{Ejecuta la extensión NA-H del núcleo C23.}
\value{Matrices de salida y diagnóstico. La ganancia K usa realimentación negativa.}
