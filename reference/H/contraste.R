# Contraste independiente. Ejecutar desde la raíz con el paquete instalado.
library(vmar.numalg)
e <- na_abrir()
f <- function(op,...) na_dinamica(e,op,...)
A <- matrix(c(0,1,0,0),2,byrow=TRUE)
B <- matrix(c(0,1),2)
U <- diag(2)
r <- matrix(1)
z <- f("care",A,B,Q=U,R=r)
stopifnot(max(abs(z$K-c(1,sqrt(3))))<1e-11,
          max(Re(eigen(A-B%*%z$K)$values))<0)
print(z)
h <- 0.1
E <- f("expm",rbind(cbind(A,B),c(0,0,0))*h)$X
F <- E[1:2,1:2]
G <- E[1:2,3,drop=FALSE]
stopifnot(max(abs(G-c(h^2/2,h)))<1e-13)
d <- f("dare",F,G,Q=U,R=r)
P <- U
for (i in seq_len(1000L)) {
    W <- crossprod(G,P)
    K <- solve(r+W%*%G,W%*%F)
    P <- U+crossprod(F,P%*%(F-G%*%K))
}
stopifnot(max(abs(P-d$X))<1e-9,max(abs(K-d$K))<1e-9,
          max(Mod(eigen(F-G%*%d$K)$values))<1)
print(d)
M <- matrix(c(-0.4,0.2,-0.3,-0.2),2)
N <- diag(c(-0.4,-0.1,-0.2))
C <- matrix(seq_len(6),2)
s <- f("schur",M)
stopifnot(max(abs(M-s$Q%*%s$T%*%t(s$Q)))<1e-11)
for (discreta in c(FALSE,TRUE)) {
    op <- if (discreta) "syld" else "sylc"
    L <- if (discreta) diag(6)-kronecker(t(N),M) else kronecker(diag(3),M)+kronecker(t(N),U)
    stopifnot(max(abs(as.vector(f(op,M,N,C)$X)-solve(L,as.vector(C))))<1e-10)
    op <- if (discreta) "lyapd" else "lyapc"
    L <- if (discreta) diag(4)-kronecker(M,M) else kronecker(U,M)+kronecker(M,U)
    stopifnot(max(abs(as.vector(f(op,M,C=U)$X)-solve(L,as.vector(if(discreta) U else -U))))<1e-10)
}
cat("NA-H R: ocho operaciones verificadas\n")
