#' Extensión diferencial nativa de NumAlg 1.2
#'
#' Construye un consumidor de primitivas de primer orden con varias tangentes,
#' productos y resolución duales, y QR sin pivoteo. Los buffers usan planos
#' contiguos en orden por filas. No realiza diferenciación de código R arbitrario.
#' @param motor Motor de `na_abrir` con extensión NA-AD-01.
#' @return Lista de funciones `layout`, `raw`, `unary`, `binary`, `gemm`,
#'   `solve`, `qr`. Las tangentes escalares son filas de una matriz; las
#'   tangentes matriciales son una lista de matrices de la misma forma.
#' @export
na_diferencial <- function(motor) {
    stopifnot(inherits(motor,"vmar_numalg_engine"))
    symbol <- function(n) getNativeSymbolInfo(n,PACKAGE=motor$dll)$address
    abi <- .C(symbol("vmar_na_ad_ffi_abi"),abi=integer(1L))$abi
    stopifnot(identical(abi,10000L))
    syml <- symbol("vmar_na_ad_ffi_layout"); symr <- symbol("vmar_na_ad_ffi_run")
    ops <- c(add=1L,sub=2L,conjugate=3L,gemm=4L,divide=5L,solve_dual=6L,unary=7L,binary=8L,qr=9L,gemm_dual=10L)
    un <- stats::setNames(seq_len(10L),c("exp","log","sqrt","pow_int","sin","cos","tan","tanh","sigmoid","neg"))
    bn <- stats::setNames(seq_len(5L),c("add","sub","mul","div","atan2"))
    request <- function(op,m,n,p,context,k) {
        stopifnot(length(op)==1L,op %in% names(ops))
        vapply(c(ops[[op]],m,n,p,context,k),.i32,integer(1L))
    }
    plan <- function(r) {
        z <- .C(syml,r,sizes=integer(3L),resources=double(3L),status=integer(1L))
        if(z$status) .fallo(z$status,"ad_layout")
        z
    }
    layout <- function(op,m,n=1L,p=1L,context=0L,k=1L) {
        z<-plan(request(op,m,n,p,context,k))
        stats::setNames(c(z$sizes,z$resources),c("a","b","out","workspace_doubles","workspace_indices","ffi_bytes"))
    }
    raw <- function(op,m,n=1L,p=1L,context=0L,k=1L,a,b=numeric()) {
        r<-request(op,m,n,p,context,k);z<-plan(r)$sizes
        stopifnot(is.numeric(a),!is.complex(a),is.numeric(b),!is.complex(b),length(a)==z[1L],length(b)==z[2L])
        x<-.C(symr,r,z,as.double(a),as.double(b),out=double(z[3L]),status=integer(1L),NAOK=TRUE)
        if(x$status) .fallo(x$status,op)
        x$out
    }
    unary <- function(op,values,tangents,exponent=1L) {
        v<-.vector(values);T<-.matriz(tangents);m<-length(v);k<-nrow(T)
        stopifnot(ncol(T)==m,op %in% names(un))
        layout("unary",m,p=exponent,context=un[[op]],k=k)
        z<-raw("unary",m,p=exponent,context=un[[op]],k=k,a=c(v,.plano(T)))
        list(value=z[seq_len(m)],tangents=.despliega(z[-seq_len(m)],k,m))
    }
    binary <- function(op,values,tangents,other,other_tangents) {
        v<-.vector(values);u<-.vector(other);T<-.matriz(tangents);U<-.matriz(other_tangents);m<-length(v);k<-nrow(T)
        stopifnot(length(u)==m,ncol(T)==m,identical(dim(T),dim(U)),op %in% names(bn))
        layout("binary",m,context=bn[[op]],k=k)
        z<-raw("binary",m,context=bn[[op]],k=k,a=c(v,.plano(T)),b=c(u,.plano(U)))
        list(value=z[seq_len(m)],tangents=.despliega(z[-seq_len(m)],k,m))
    }
    planes <- function(A,T) {
        stopifnot(is.list(T),all(vapply(T,function(t) identical(dim(A),dim(t)),logical(1L))))
        c(.plano(A),unlist(lapply(T,.plano),use.names=FALSE))
    }
    matrixop <- function(op,A,At,B,Bt) {
        A<-.matriz(A);B<-.matriz(B);m<-nrow(A);n<-ncol(A);p<-ncol(B);k<-length(At)
        stopifnot(nrow(B)==n,length(Bt)==k,k>0L)
        layout(op,m,n,p,k=k)
        z<-raw(op,m,n,p,k=k,a=planes(A,At),b=planes(B,Bt))
        lapply(0:k,function(i) .despliega(.parte(z,i*m*p,m*p),m,p))
    }
    gemm <- function(A,At,B,Bt) matrixop("gemm_dual",A,At,B,Bt)
    solve <- function(A,At,B,Bt) matrixop("solve_dual",A,At,B,Bt)
    qr <- function(A,diagnostics=FALSE) {
        A<-.matriz(A);m<-nrow(A);n<-ncol(A);q<-min(m,n);layout("qr",m,n)
        z<-raw("qr",m,n,a=.plano(A));Q<-.despliega(z[seq_len(m*q)],m,q);R<-.despliega(z[-seq_len(m*q)],q,n)
        ans<-list(Q=Q,R=R,diagonal=diag(R))
        if(isTRUE(diagnostics)) {
            norm<-na_norm_frobenius(motor,A);res<-na_norm_frobenius(motor,na_sub_mat(motor,A,na_gemm(motor,Q,R)))
            ans$quality<-list(reconstruction=if(norm>0)res/norm else res,orthogonality=na_norm_frobenius(motor,na_sub_mat(motor,na_gemm(motor,na_transpose(motor,Q),Q),diag(q))))
        }
        ans
    }
    list(layout=layout,raw=raw,unary=unary,binary=binary,gemm=gemm,solve=solve,qr=qr)
}
