test_that("structured algebra consumes the existing engine", {
    skip_if(!nzchar(Sys.getenv("VMAR_NUMALG_LIBRARY_PATH")))
    na<-na_abrir(); c0<-na_estructurada(na)
    A<-c0$cartesian(matrix(c(1+1i,0,0,2-1i),2,2)); B<-c0$cartesian(matrix(c(3+1i,1+3i),2,1))
    expect_equal(c0$as_complex(c0$solve(A,B)),matrix(c(2-1i,-.2+1.4i),2,1))
    expect_equal(c0$rank(A)$rank,2L)
    expect_equal(c0$as_complex(c0$pinv(A)),solve(c0$as_complex(A)))
    H<-c0$cartesian(matrix(c(2,1i,-1i,2),2,2,byrow=TRUE))
    expect_equal(c0$eigh_values(H)$values,c(1,3))
    expect_equal(c0$to_polar(c0$from_polar(5,atan2(4,3))),c(radius=5,phase=atan2(4,3)))
    expect_equal(c0$dot(c0$cartesian(matrix(c(1e16+1e16i,1),1)),c0$cartesian(matrix(c(1-1i,1),1))),1-2e16i)
    for (dom in c("complex","dual","split")) {
        d<-na_estructurada(na,dom);a<-d$pair(matrix(2,1),matrix(3,1));b<-d$pair(matrix(1,1),matrix(-2,1))
        expect_equal(d$solve(a,d$gemm(a,b)),b)
    }
    d<-na_estructurada(na,"dual"); eps<-d$pair(matrix(0,1),matrix(1,1))
    expect_equal(d$gemm(eps,eps),d$pair(matrix(0,1),matrix(0,1)))
    expect_error(d$solve(eps,eps));expect_error(d$norm(eps));expect_error(c0$gemm(A,eps))
})
