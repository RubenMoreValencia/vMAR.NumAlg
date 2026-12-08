library(vmar.numalg)
na<-na_abrir()
for(dominio in c("complex","dual","split")) {
    ctx<-na_estructurada(na,dominio)
    print(ctx$gemm(ctx$pair(matrix(2,1),matrix(3,1)),ctx$pair(matrix(1,1),matrix(-2,1))))
}
cx<-na_estructurada(na)
A<-cx$cartesian(matrix(c(1+1i,0,0,2-1i),2));b<-cx$cartesian(matrix(c(3+1i,1+3i),2,1))
print(cx$as_complex(cx$solve(A,b)))
print(cx$to_polar(cx$from_polar(5,atan2(4,3))))
H<-cx$cartesian(matrix(c(2,1i,-1i,2),2,byrow=TRUE)); print(cx$eigh_values(H)$values)
