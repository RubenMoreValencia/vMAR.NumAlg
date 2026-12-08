# Contraste independiente de la salida del consumidor C23 instalado.
# Ejecutar scripts/validar.sh antes de source; ruta alternativa en NUMALG_CSV.
ruta <- Sys.getenv('NUMALG_CSV', 'build-evidence/consumidor.csv')
d <- read.csv(ruta, stringsAsFactors=FALSE)
A <- matrix(1:6,2,byrow=TRUE); B <- matrix(c(1,2,0,1,-1,0),3,byrow=TRUE)
referencias <- list(R01=sqrt(sum(c(3,4)^2)),R02=sum(abs(c(-3,4))),R03=max(abs(c(-3,4))),R04=sum(c(1,2,3)*c(4,-5,6)),R05=sqrt(sum((c(3,4)-c(0,0))^2)),R06=as.vector(t(outer(c(1,2),c(3,4,5)))),R07=as.vector(A%*%c(1,0,-1)),R08=as.vector(t(A%*%B)),R09=as.vector(A),R10=sqrt(sum(matrix(c(1,2,2,4),2)^2)))
stopifnot(setequal(unique(d$id),names(referencias)),!anyDuplicated(d[c('id','index')]))
for (id in names(referencias)) { a <- d[d$id==id,]; a <- a[order(a$index),]; e <- referencias[[id]]; stopifnot(identical(as.integer(a$index),seq_along(e)-1L),isTRUE(all.equal(a$value,e,tolerance=1e-13,check.attributes=FALSE))); cat(id,'PASS\n') }
cat('PASS R-C23 independiente: 10/10 casos ordinarios del consumidor instalado\n')
