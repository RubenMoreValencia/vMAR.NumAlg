\name{na_ffi}
\alias{na_layout}
\alias{na_ejecutar}
\alias{na_operaciones}
\title{Contrato de buffers planos FFI v1}
\usage{
na_layout(motor, operacion, m, n = 1L, p = 1L, espacio = 0L)
na_ejecutar(motor, operacion, m, n = 1L, p = 1L,
                        a = numeric(), b = numeric(), c = numeric(),
                        d = numeric(), e = numeric(), parametros = numeric(), espacio = 0L)
na_operaciones()
}
\arguments{
  \item{motor}{Objeto obtenido con na_abrir().}
  \item{operacion}{Nombre o identificador numérico de la operación FFI.}
  \item{m,n,p}{Dimensiones positivas de la solicitud.}
  \item{espacio}{Nombre de espacio fundamental o índice 0 a 3.}
  \item{a,b,c,d,e}{Buffers planos de entrada, en orden por filas.}
  \item{parametros}{Parámetros escalares de la operación.}
}
\description{
Consulta tamaños o ejecuta cualquiera de los 44 identificadores de operación. Matrices planas en orden por filas; permutaciones base cero; tamaños exactos en elementos double. Los errores nativos tienen clase vmar_numalg_error y campo codigo. El límite de payload nativo es 256 MiB; R puede necesitar copias adicionales. Consulte docs/FFI_OPERATIONS.csv y docs/FFI_V1.md del proyecto.
}
\value{
na_layout devuelve siete tamaños; na_ejecutar devuelve el vector plano confirmado. na_operaciones devuelve el catálogo de identificadores.
}
