#' Representaciones algebraicas estructuradas
#'
#' Selecciona un contexto algebraico sobre el mismo motor real. Los objetos
#' contienen dos matrices de componentes y el dominio. No convierte dominios
#' de manera implícita. Las operaciones espectrales y el producto hermítico
#' son exclusivos del dominio complejo; los factores reales no son bases
#' complejas. Las conversiones polares son escalares, con fase en radianes.
#' @param motor Motor obtenido con `na_abrir`.
#' @param dominio `complex`, `dual` o `split`.
#' @return Lista de funciones para construir pares, representar bloques,
#'   sumar, restar, conjugar, multiplicar, dividir escalares y resolver.
#'   `gemm_blocks` y `solve_blocks` conservan la ruta por bloques como
#'   referencia explícita, no como sustitución automática. En el dominio complejo
#'   también incluye producto hermítico, norma, conversiones polares,
#'   pseudoinversa, mínimos cuadrados, rango, regularización y espectro hermítico.
#' @export
na_estructurada <- function(motor, dominio = "complex") {
    stopifnot(is.character(dominio), length(dominio) == 1L,
              dominio %in% c("complex", "dual", "split"))
    s <- c(complex = -1, dual = 0, split = 1)[[dominio]]
    mat <- function(x) {
        stopifnot(is.matrix(x), is.numeric(x), !is.complex(x),
                  all(dim(x) > 0L), all(is.finite(x)))
        matrix(as.double(x), nrow(x), ncol(x))
    }
    pair <- function(real, imag) {
        real <- mat(real); imag <- mat(imag)
        stopifnot(identical(dim(real), dim(imag)))
        list(domain = dominio, real = real, imag = imag)
    }
    check <- function(A) {
        stopifnot(is.list(A), identical(A$domain, dominio))
        pair(A$real, A$imag)
    }
    cx <- function() stopifnot(dominio == "complex")
    cartesian <- function(A) {
        cx(); stopifnot(is.matrix(A), is.numeric(A) || is.complex(A))
        pair(Re(A), Im(A))
    }
    as_complex <- function(A) {
        cx(); A <- check(A)
        matrix(complex(real = as.vector(A$real), imaginary = as.vector(A$imag)), nrow(A$real), ncol(A$real))
    }
    stack <- function(A) { A <- check(A); rbind(A$real, A$imag) }
    unstack <- function(M) {
        stopifnot(nrow(M) %% 2L == 0L, nrow(M) > 0L)
        n <- nrow(M) %/% 2L
        pair(M[seq_len(n), , drop = FALSE], M[n + seq_len(n), , drop = FALSE])
    }
    embed <- function(A) {
        A <- check(A); rbind(cbind(A$real, s*A$imag), cbind(A$imag, A$real))
    }
    packed <- function(A) { A <- check(A); c(.plano(A$real),.plano(A$imag)) }
    native_result <- function(z,m,n) pair(.despliega(z[seq_len(m*n)],m,n),.despliega(z[-seq_len(m*n)],m,n))
    native <- function(op,A,B=NULL) {
        A<-check(A); m<-nrow(A$real);n<-ncol(A$real)
        if(!is.null(B)){ B<-check(B);stopifnot(identical(dim(A$real),dim(B$real))) }
        ad<-na_diferencial(motor);ad$layout(op,m,n,context=s)
        native_result(ad$raw(op,m,n,context=s,a=packed(A),b=if(is.null(B))numeric() else packed(B)),m,n)
    }
    add <- function(A,B) native("add",A,B)
    sub <- function(A,B) native("sub",A,B)
    conjugate <- function(A) native("conjugate",A)
    divide <- function(A,B) native("divide",A,B)
    adjoint <- function(A) { cx(); A <- conjugate(A); pair(na_transpose(motor,A$real),na_transpose(motor,A$imag)) }
    gemm_blocks <- function(A,B) {
        A <- check(A); B <- check(B)
        stopifnot(ncol(A$real)==nrow(B$real))
        na_layout(motor,"gemm",2*nrow(A$real),2*ncol(A$real),ncol(B$real))
        unstack(na_gemm(motor,embed(A),stack(B)))
    }
    solve_blocks <- function(A,B) {
        A <- check(A); B <- check(B); m <- nrow(A$real)
        stopifnot(ncol(A$real)==m,nrow(B$real)==m)
        na_layout(motor,"lu",2*m,2*m)
        na_layout(motor,"lu_solve",2*m,2*m,ncol(B$real))
        unstack(na_solve(motor,embed(A),stack(B)))
    }
    gemm <- function(A,B) {
        A<-check(A);B<-check(B);m<-nrow(A$real);n<-ncol(A$real);p<-ncol(B$real)
        stopifnot(nrow(B$real)==n);ad<-na_diferencial(motor);ad$layout("gemm",m,n,p,context=s)
        native_result(ad$raw("gemm",m,n,p,context=s,a=packed(A),b=packed(B)),m,p)
    }
    solve <- function(A,B) {
        if(dominio!="dual")return(solve_blocks(A,B))
        A<-check(A);B<-check(B);m<-nrow(A$real);n<-ncol(A$real);p<-ncol(B$real)
        stopifnot(m==n,nrow(B$real)==m);ad<-na_diferencial(motor);ad$layout("solve_dual",m,n,p)
        native_result(ad$raw("solve_dual",m,n,p,a=packed(A),b=packed(B)),m,p)
    }
    dot <- function(A,B) {
        cx(); A <- check(A); B <- check(B); stopifnot(identical(dim(A$real),dim(B$real)))
        a<-as.vector(A$real); b<-as.vector(A$imag); c0<-as.vector(B$real); d<-as.vector(B$imag)
        complex(real=na_dot(motor,c(a,b),c(c0,d)),imaginary=na_dot(motor,c(a,-b),c(d,c0)))
    }
    norm <- function(A) { cx(); na_norm_frobenius(motor,stack(A)) }
    from_polar <- function(r,theta) {
        cx(); stopifnot(is.numeric(r), !is.complex(r), length(r)==1L,is.finite(r),r>=0,
                       is.numeric(theta),!is.complex(theta),length(theta)==1L,is.finite(theta))
        if(r==0) return(pair(matrix(0,1,1),matrix(0,1,1)))
        z<-na_scale_vec(motor,r,c(cos(theta),sin(theta)))
        pair(matrix(z[1L],1,1),matrix(z[2L],1,1))
    }
    to_polar <- function(A) {
        cx(); A<-check(A);stopifnot(identical(dim(A$real),c(1L,1L)))
        r<-norm(A);theta<-if(r==0) 0 else atan2(A$imag[1L],A$real[1L]);if(theta == -pi) theta<-pi
        c(radius=r,phase=theta)
    }
    svd_real <- function(A,rotation_rtol=8*2^-53,max_sweeps=100L) {
        cx(); A<-check(A);na_layout(motor,"svd",2*nrow(A$real),2*ncol(A$real))
        na_svd(motor,embed(A),rotation_rtol,max_sweeps)
    }
    rank_real <- function(f,atol,rtol,pair_rtol) {
        stopifnot(length(pair_rtol)==1L,is.finite(pair_rtol),pair_rtol>=0,pair_rtol<1)
        z<-f$sigma; info<-na_rank(motor,z,atol,rtol);r<-info$rank
        if(length(z)%%2L || r%%2L) stop("Rank threshold splits a singular pair.",call.=FALSE)
        if(r>0L) {
            idx<-seq.int(1L,r,by=2L)
            if(any((z[idx]-z[idx+1L])/z[idx]>pair_rtol)) stop("Unresolved retained singular pair.",call.=FALSE)
        }
        list(rank=r%/%2L,real_rank=r,threshold=info$threshold,pairs=matrix(z,ncol=2L,byrow=TRUE),quality_real=f$quality)
    }
    rank <- function(A,atol=0,rtol=1e-14,pair_rtol=1e-10,...) rank_real(svd_real(A,...),atol,rtol,pair_rtol)
    lstsq <- function(A,B,atol=0,rtol=1e-14,pair_rtol=1e-10,...) {
        A<-check(A);B<-check(B);stopifnot(nrow(A$real)==nrow(B$real))
        f<-svd_real(A,...);rank_real(f,atol,rtol,pair_rtol)
        unstack(na_lstsq(motor,f,stack(B),atol,rtol))
    }
    pinv <- function(A,atol=0,rtol=1e-14,pair_rtol=1e-10,...) {
        cx();A<-check(A);m<-nrow(A$real);na_layout(motor,"lstsq",2*m,2*ncol(A$real),m)
        lstsq(A,pair(diag(m),matrix(0,m,m)),atol,rtol,pair_rtol,...)
    }
    tikhonov <- function(A,B,lambda,...) {
        A<-check(A);B<-check(B);stopifnot(nrow(A$real)==nrow(B$real))
        unstack(na_tikhonov(motor,svd_real(A,...),stack(B),lambda))
    }
    eigh_values <- function(A,pair_rtol=1e-10,...) {
        cx();A<-check(A);m<-nrow(A$real);stopifnot(ncol(A$real)==m,
            all(A$real==t(A$real)),all(A$imag== -t(A$imag)),
            length(pair_rtol)==1L,is.finite(pair_rtol),pair_rtol>=0,pair_rtol<1)
        na_layout(motor,"eigh",2*m,2*m); f<-na_eigh(motor,embed(A),...);z<-f$values
        P<-matrix(z,ncol=2L,byrow=TRUE);scale<-max(abs(z))
        if(scale>0 && any(abs(P[,1L]/scale-P[,2L]/scale)>pair_rtol)) stop("Unresolved Hermitian eigenvalue pair.",call.=FALSE)
        list(values=vapply(seq_len(m),function(i) na_dot(motor,P[i,],c(.5,.5)),numeric(1L)),pairs=P,quality_real=f$quality)
    }
    list(pair=pair,cartesian=cartesian,as_complex=as_complex,stack=stack,embed=embed,
         add=add,sub=sub,conjugate=conjugate,divide=divide,adjoint=adjoint,gemm=gemm,solve=solve,
         gemm_blocks=gemm_blocks,solve_blocks=solve_blocks,
         dot=dot,norm=norm,from_polar=from_polar,to_polar=to_polar,rank=rank,
         lstsq=lstsq,pinv=pinv,tikhonov=tikhonov,eigh_values=eigh_values)
}
