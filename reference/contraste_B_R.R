# R base, referencias calculadas independientemente del consumidor C23 instalado.
ruta <- Sys.getenv("NUMALG_B_CSV", "build-evidence/consumidor_B.csv")
d <- read.csv(ruta, stringsAsFactors=FALSE)
L <- matrix(c(2,0,0,3,1,0,1,-1,4),3,byrow=TRUE)
A <- matrix(c(0,2,1,3),2,byrow=TRUE)
M <- cbind(1,0:2); b <- c(1,2,2); z <- qr.solve(M,b)
C <- matrix(c(4,2,2,3),2,byrow=TRUE)
D <- diag(c(1,1e-6)); E <- diag(c(1,2)); x <- c(1,1); rhs <- c(2,1)
r <- rhs-E%*%x
eta <- max(abs(r))/(max(rowSums(abs(E)))*max(abs(x))+max(abs(rhs)))
berr <- max(abs(r)/(abs(E)%*%abs(x)+abs(rhs)))
V <- outer(0:4,-2:2,function(k,t)t^k)
detA <- determinant(A, logarithm=TRUE)
referencias <- list(B01=forwardsolve(L,c(4,7,9)),B02=backsolve(t(L),c(9,-1,8)),B03=solve(A,c(4,7)),B04=as.vector(t(solve(A,A))),B05=as.vector(t(M)),B06=as.vector(diag(2)),B07=z,B08=as.vector(crossprod(M,b-M%*%z)),B09=as.vector(t(crossprod(chol(C)))),B10=c(detA$sign,as.numeric(detA$modulus)),B11=solve(V,c(0,1,0,0,0)),B12=solve(C,c(8,8)),B13=1/(max(rowSums(abs(D)))*max(rowSums(abs(solve(D))))),B14=c(eta,berr),B15=solve(matrix(c(4,1,1,3),2),c(6,7)))
stopifnot(setequal(unique(d$id),names(referencias)),!anyDuplicated(d[c('id','index')]))
for (id in names(referencias)) {
    a <- d[d$id==id,]; a <- a[order(a$index),]; e <- as.numeric(referencias[[id]])
    stopifnot(identical(as.integer(a$index),seq_along(e)-1L),all(is.finite(a$value)),max(abs(a$value-e)) <= 1e-12*max(1,max(abs(e))))
    if (id=='B13') stopifnot(abs(a$value/e-1)<=1e-12)
    cat(id,'PASS\n')
}
cat(sprintf('PASS R-C23 B independiente: %d/%d casos, %d valores del consumidor instalado\n',length(referencias),length(referencias),nrow(d)))
