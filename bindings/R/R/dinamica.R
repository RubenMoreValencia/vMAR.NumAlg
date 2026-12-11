#' Álgebra matricial para sistemas dinámicos
#'
#' Las operaciones sylc y syld resuelven AX+XB=C y X-AXB=C.
#' lyapc y lyapd resuelven AX+XA transpuesta=-C y X-AXA transpuesta=C.
#' care y dare devuelven X y la ganancia K para realimentación negativa.
#' @param motor Resultado de na_abrir().
#' @param operacion Una de schur, expm, sylc, syld, lyapc, lyapd, care o dare.
#' @param A Matriz cuadrada real.
#' @param B Matriz derecha de Sylvester o de entradas de Riccati.
#' @param C Término independiente de Sylvester o Lyapunov.
#' @param Q,R Pesos de estado y entrada de Riccati.
#' @param iteraciones Presupuesto por proceso iterativo.
#' @return Lista con matrices de salida y diagnóstico numérico.
#' @export
na_dinamica <- function(motor, operacion, A, B = NULL, C = NULL,
                        Q = NULL, R = NULL, iteraciones = 4096L) {
    op <- match(operacion, c("schur","expm","sylc","syld","lyapc","lyapd","care","dare"))
    stopifnot(length(op)==1L, !is.na(op), length(iteraciones)==1L,
              is.finite(iteraciones), iteraciones>=1, iteraciones<=.Machine$integer.max,
              iteraciones==floor(iteraciones))
    bloque <- function(x, nr, nc) {
        stopifnot(is.matrix(x), is.numeric(x), !is.complex(x), nrow(x)==nr,
                  ncol(x)==nc, nr>0, nc>0)
        as.double(t(x))
    }
    n <- nrow(A)
    a <- bloque(A,n,n)
    m <- n
    if (op %in% 3:4) {
        m <- ncol(B)
        a <- c(a,bloque(B,m,m),bloque(C,n,m))
    }
    if (op %in% 5:6) a <- c(a,bloque(C,n,n))
    if (op>=7L) {
        m <- ncol(B)
        a <- c(a,bloque(B,n,m),bloque(Q,n,n),bloque(R,m,m))
    }
    d <- as.double(n)*n
    f <- as.double(n)*m
    no <- 6 + (if (op==1L) 2*d+2*n else if (op>=7L) d+f else f)
    stopifnot(no<=.Machine$integer.max, length(a)<=.Machine$integer.max)
    req <- as.integer(c(10000,op,n,m,iteraciones,length(a),no))
    ptr <- getNativeSymbolInfo("vmar_nah_ffi_v1",PACKAGE=motor$dll)$address
    z <- .C(ptr,req,a,y=double(no),status=integer(1L),NAOK=TRUE)
    if (z$status!=0L) .fallo(z$status,operacion)
    y <- z$y
    mat <- function(i,r,k) matrix(y[i+seq_len(r*k)],r,k,byrow=TRUE)
    ans <- if (op==1L) {
        list(Q=mat(0,n,n),T=mat(d,n,n),wr=y[2*d+seq_len(n)],wi=y[2*d+n+seq_len(n)])
    } else if (op>=7L) list(X=mat(0,n,n),K=mat(d,m,n)) else list(X=mat(0,n,m))
    ans$quality <- stats::setNames(y[no-6+seq_len(6)],
        c("iterations","squarings","residual","orthogonality","pivot_ratio","margin"))
    ans
}
