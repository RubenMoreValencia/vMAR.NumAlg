# Ejecutar con source("scripts/validar_1_3.R", encoding="UTF-8") desde la raíz.
local({
    stopifnot(file.exists("include/vmar_numalg/dynamics.h"))
    anterior <- Sys.getenv("PATH")
    on.exit(Sys.setenv(PATH=anterior),add=TRUE)
    Sys.setenv(PATH=paste(anterior,"/opt/homebrew/bin","/usr/local/bin",
                         "/Applications/CMake.app/Contents/bin",sep=.Platform$path.sep))
    programas <- c("sh","cmake","ctest","python3","Rscript","R",Sys.getenv("CC","clang"))
    faltan <- programas[!nzchar(Sys.which(programas))]
    if (length(faltan)) stop("Programas pendientes: ",paste(faltan,collapse=", "))
    for (pkg in c("roxygen2","testthat")) {
        if (!requireNamespace(pkg,quietly=TRUE)) stop("Instale previamente ",pkg)
    }
    if (system2("python3",c("-c",shQuote("import sys, pip, numpy, scipy; assert sys.version_info >= (3,10)")))!=0)
        stop("El python3 seleccionado necesita Python >=3.10, pip, NumPy y SciPy para los contrastes.")
    codigo <- system2("sh","scripts/validar_1_3.sh")
    if (codigo!=0) stop("Revisar build-evidence y la primera prueba fallida. Código ",codigo)
    cat("Validación 1.3.0 terminada. Revise build-evidence.\n")
})
