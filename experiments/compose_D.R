# Source actual data from the native consumer and call installed R FFI wrappers.
library(vmar.numalg)
args <- commandArgs(trailingOnly=TRUE)
entrada <- if(length(args)>=1L) args[1L] else Sys.getenv("NUMALG_D_COMPOSITION_CSV","build-evidence/composition_C23.csv")
salida <- if(length(args)>=2L) args[2L] else Sys.getenv("NUMALG_D_COMPOSITION_R_CSV","build-evidence/composition_R.csv")
hilbert <- if(length(args)>=3L) args[3L] else "reference/D/hilbert_input.tsv"
ref <- read.csv(entrada,colClasses="character",check.names=FALSE)
from_bits <- function(h) vapply(h,function(s) readBin(as.raw(strtoi(substring(s,seq(1L,15L,2L),seq(2L,16L,2L)),16L)),"double",n=1L,size=8L,endian="big"),numeric(1L),USE.NAMES=FALSE)
bits <- function(x) vapply(x,function(y) paste(as.character(writeBin(y,raw(),size=8L,endian="big")),collapse=""),character(1L),USE.NAMES=FALSE)
select <- function(caso,campo) {
    a <- ref[ref$case==caso & ref$field==campo,,drop=FALSE]
    stopifnot(nrow(a)>0L, identical(as.integer(a$index),seq_len(nrow(a))-1L)); a
}
val <- function(caso,campo) from_bits(select(caso,campo)$bits)
filas <- list()
check <- function(caso,campo,x) {
    a <- select(caso,campo); x <- as.double(x)
    stopifnot(length(x)==nrow(a),identical(bits(x),unname(a$bits)))
    filas[[length(filas)+1L]] <<- data.frame(case=caso,field=campo,index=seq_along(x)-1L,bits=bits(x),value=x)
}
plano <- function(x) as.double(t(x))
e <- na_abrir()
V <- outer(0:4,-2:2,function(i,t) t^i)
w <- drop(na_solve(e,V,c(0,1,0,0,0)));check("E01","weights",w)
d <- na_dot(e,w,val("E01","samples"))/val("E01","h");check("E01","derivative",d)
stopifnot(abs(d-val("E01","analytic_derivative"))<1e-6)
cat("E01 PASS R: EQUDIF samples + NumAlg weights\n")
H <- matrix(val("E02","hessian"),2,2,byrow=TRUE);eig <- na_eigh(e,H)
check("E02","eigenvalues",eig$values);check("E02","residual",eig$quality$residual_left)
stopifnot(max(abs(eig$values-c(7-3*sqrt(2),7+3*sqrt(2))))<1e-12)
cat("E02 PASS R: vMAR Hessian + NumAlg eigensystem\n")
h <- read.delim(hilbert,colClasses="character",quote="",comment.char="");h <- h[h$n=="10",,drop=FALSE]
a <- matrix(from_bits(strsplit(h$a,";",fixed=TRUE)[[1L]]),10,10,byrow=TRUE); b <- from_bits(strsplit(h$b,";",fixed=TRUE)[[1L]])
f <- na_lu(e,a);initial <- drop(na_lu_solve(e,f,b));check("E03","initial",initial);prev <- 1
for(budget in c(0L,1L,8L)) {
    r <- na_lu_refine(e,a,f,b,initial,max_iterations=budget);q <- r$quality
    check("E03",paste0("x",budget),r$x)
    check("E03",paste0("quality",budget),unlist(q[c("eta_inf","berr","rcond_inf","iterations","available","warnings")],use.names=FALSE))
    stopifnot(q$eta_inf<=prev);prev <- q$eta_inf
}
cat("E03 PASS R: same sealed Hilbert confirmed states\n")
f <- na_svd(e,matrix(c(1,1,0,0,0,2),2,3,byrow=TRUE))
check("E04","solution",plano(na_lstsq(e,f,c(2,4))))
check("E04","null_motion",plano(na_project(e,f,c(1,-1,0),"right_null")))
cat("E04 PASS R: redundant Jacobian\n")
f <- na_svd(e,diag(c(1,.01,.0001)))
for(i in c("positive","negative")) {
    eps <- if(i=="positive") .001 else -.001
    x <- plano(na_tikhonov(e,f,c(1,.01,.0001+eps),.001));check("E05",i,x)
    s <- c(1,.01,.0001); b <- c(1,.01,.0001+eps);stopifnot(max(abs(x-s*b/(s*s+1e-6)))<1e-12)
}
cat("E05 PASS R: Tikhonov with two noise directions\n")
res <- do.call(rbind,filas)
write.table(res,salida,sep=",",row.names=FALSE,col.names=TRUE,quote=FALSE)
cat(sprintf("PASS composicion R-C23: 5/5 experiencias; %d valores bit a bit\n",nrow(res)))
