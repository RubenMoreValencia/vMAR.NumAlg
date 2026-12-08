# R base independent ordinary reference; not NumAlg C23
n <- 0L
check <- function(ok) {stopifnot(isTRUE(ok)); n <<- n+1L}
near <- function(a,b) max(abs(a-b)) < 1e-12
A <- matrix(c(4,3,3,10),2)
e <- eigen(A,symmetric=TRUE)
check(near(sort(e$values), c(7-3*sqrt(2),7+3*sqrt(2))))
check(near(A%*%e$vectors, sweep(e$vectors,2,e$values,'*')))
check(near(crossprod(e$vectors),diag(2)))
A <- outer(1:3,c(1,2)); s <- svd(A)
check(near(s$d,c(sqrt(70),0)))
check(near(s$u%*%diag(s$d)%*%t(s$v),A))
Z <- s$v[,1,drop=FALSE]%*%t(s$u[,1,drop=FALSE])/s$d[1]
check(near(A%*%Z%*%A,A)); check(near(Z%*%A%*%Z,Z)); check(near(t(A%*%Z),A%*%Z)); check(near(t(Z%*%A),Z%*%A))
A <- rbind(c(1,1,0),c(0,0,2)); s <- svd(A); x <- s$v%*%((t(s$u)%*%c(2,4))/s$d)
check(near(x,c(1,1,2))); check(near(A%*%x,c(2,4)))
d <- c(1,1e-2,1e-4); b <- d+c(0,0,1e-3); lam <- .001; x <- d*b/(d*d+lam*lam)
check(near(d*(d*x-b)+lam*lam*x,rep(0,3)))
check(sqrt(sum((x-1)^2)) < 1)
cat(sprintf('PASS R independiente: %d comprobaciones; sin NumAlg C23\n',n))
