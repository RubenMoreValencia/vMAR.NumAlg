\name{na_abrir}
\alias{na_abrir}
\title{Abrir una biblioteca NumAlg instalada}
\usage{
na_abrir(biblioteca = Sys.getenv("VMAR_NUMALG_LIBRARY_PATH"))
}
\arguments{
  \item{biblioteca}{Ruta al archivo .dylib o .so instalado. Por defecto se lee VMAR_NUMALG_LIBRARY_PATH.}
}
\description{
Abre explícitamente la biblioteca compartida C23 y verifica el protocolo FFI candidato 1.0.0. No busca otras bibliotecas ni implementa algoritmos en R. El objeto conserva los símbolos nativos mientras dure la sesión.
}
\value{
Objeto vmar_numalg_engine con símbolos nativos y ruta.
}
\examples{
if (nzchar(Sys.getenv("VMAR_NUMALG_LIBRARY_PATH"))) {
motor <- na_abrir()
na_dot(motor, c(1e16, 1, -1e16), rep(1, 3))
}
}
