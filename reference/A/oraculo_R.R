# Oráculo independiente para casos ordinarios; no motor C23.
# No pretende verificar redondeo correcto ni extremos de cancelación.
igual <- function(a,b) stopifnot(isTRUE(all.equal(a,b,tolerance=1e-13,check.attributes=FALSE)))
norma2 <- function(x) { s <- max(abs(x)); if(s==0) return(0); s*sqrt(sum((x/s)^2)) }
igual(norma2(c(3,4)),5)
igual(sum(abs(c(-3,4))),7)
igual(max(abs(c(-3,4))),4)
igual(sum(c(1,2,3)*c(4,-5,6)),12)
igual(norma2(c(3,4)-c(0,0)),5)
igual(outer(c(1,2),c(3,4,5)),matrix(c(3,4,5,6,8,10),2,byrow=TRUE))
a <- matrix(1:6,2,byrow=TRUE); b <- matrix(c(1,2,0,1,-1,0),3,byrow=TRUE)
igual(as.vector(a %*% c(1,0,-1)),c(-2,-2))
igual(a %*% b,matrix(c(-2,4,-2,13),2,byrow=TRUE))
igual(t(a),matrix(c(1,4,2,5,3,6),3,byrow=TRUE))
igual(norma2(as.vector(matrix(c(1,2,2,4),2))),5)
cat('PASS R independiente: 10 casos ordinarios; sin motor NumAlg C23\n')
