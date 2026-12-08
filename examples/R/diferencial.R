library(vmar.numalg)
motor <- na_abrir(); ad <- na_diferencial(motor)
print(ad$unary("sin",c(.5,1),diag(2)))
A <- matrix(c(2,1,1,3),2,byrow=TRUE); B <- matrix(c(1,2),2,1)
print(ad$solve(A,list(diag(2)),B,list(matrix(0,2,1))))
print(ad$qr(matrix(c(1,10,2,3,3,4),3,byrow=TRUE),diagnostics=TRUE))
print(ad$layout("solve_dual",128L,128L,4L))
for (dom in c("complex","dual","split")) {
    c0 <- na_estructurada(motor,dom)
    a <- c0$pair(matrix(2,1,1),matrix(3,1,1))
    b <- c0$pair(matrix(1,1,1),matrix(-2,1,1))
    print(c0$gemm(a,b));print(c0$divide(a,b))
}
