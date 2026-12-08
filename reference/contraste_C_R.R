# R base independiente, compara CSV del consumidor instalado, no llama LAPACK como motor NumAlg.
ruta <- Sys.getenv("NUMALG_C_CSV", "build-evidence/consumidor_C.csv")
d <- read.csv(ruta,stringsAsFactors=FALSE)
a <- matrix(c(4,3,3,10),2); c1 <- outer(1:3,c(1,2)); s <- svd(c1); z <- s$v[,1,drop=FALSE]%*%t(s$u[,1,drop=FALSE])/s$d[1]; b <- c(1,0,1)
w <- rbind(c(1,1,0),c(0,0,2)); sw <- svd(w); sigma <- c(1,.01,.0001); y <- c(1,.01,.0011)
refs <- list(C01=sort(eigen(a,symmetric=TRUE)$values),C02=c(0,0),C03=s$d,C04=rep(0,5),C05=1,C06=as.vector(t(z)),C07=as.vector(z%*%b),C08=as.vector(c1%*%z%*%b),C09=as.vector(t(diag(2)-z%*%c1)),C10=as.vector(sw$v%*%(crossprod(sw$u,c(2,4))/sw$d)),C11=sigma*y/(sigma^2+1e-6),C12=.5,C13=c(1,1))
stopifnot(setequal(unique(d$id),names(refs)),!anyDuplicated(d[c('id','index')]))
for(id in names(refs)){a <- d[d$id==id,]; a <- a[order(a$index),]; e <- as.numeric(refs[[id]]);stopifnot(identical(as.integer(a$index),seq_along(e)-1L),all(is.finite(a$value)),max(abs(a$value-e))<=1e-12*max(1,max(abs(e))));cat(id,'PASS\n')}
cat(sprintf('PASS R-C23 C independiente: %d/%d casos, %d valores del consumidor instalado\n',length(refs),length(refs),nrow(d)))
