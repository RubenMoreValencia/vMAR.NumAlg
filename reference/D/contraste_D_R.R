# Independent cross-language transport test against direct native outputs.
# Usage: Rscript reference/D/contraste_D_R.R direct.csv R.csv
# In RStudio source this file with environment NUMALG_D_DIRECT_CSV, NUMALG_D_R_CSV.
library(vmar.numalg)
args <- commandArgs(trailingOnly = TRUE)
entrada <- if (length(args) >= 1L) args[1L] else Sys.getenv("NUMALG_D_DIRECT_CSV", "build-evidence/ffi_direct.csv")
salida <- if (length(args) >= 2L) args[2L] else Sys.getenv("NUMALG_D_R_CSV", "build-evidence/ffi_R.csv")
decodificar <- function(s) {
    if (identical(s, "-")) return(numeric())
    vals <- strsplit(s, ";", fixed = TRUE)[[1L]]
    vapply(vals, function(h) {
        stopifnot(nchar(h) == 16L)
        b <- as.raw(strtoi(substring(h, seq(1L,15L,2L), seq(2L,16L,2L)), base = 16L))
        readBin(b, "double", n = 1L, size = 8L, endian = "big")
    }, numeric(1L), USE.NAMES = FALSE)
}
bits <- function(x) vapply(x, function(y) paste(as.character(writeBin(y, raw(), size = 8L, endian = "big")), collapse = ""), character(1L), USE.NAMES = FALSE)
motor <- na_abrir()
banco <- read.delim(system.file("extdata", "ffi_bank.tsv", package = "vmar.numalg"),
                    colClasses = "character", check.names = FALSE, quote = "", comment.char = "")
ref <- read.csv(entrada, colClasses = "character", check.names = FALSE)
stopifnot(nrow(banco) == 52L, nrow(ref) == 230L, length(unique(banco$op)) == 44L,
          !anyDuplicated(paste(ref$id, ref$index, sep = ":")))
filas <- vector("list", nrow(banco))
for (i in seq_len(nrow(banco))) {
    r <- banco[i, , drop = FALSE]
    o <- na_ejecutar(motor, as.integer(r$op), as.integer(r$m), as.integer(r$n), as.integer(r$p),
        a = decodificar(r$a), b = decodificar(r$b), c = decodificar(r$c), d = decodificar(r$d),
        e = decodificar(r$e), parametros = decodificar(r$params), espacio = as.integer(r$space))
    stopifnot(length(o) == as.integer(r$out_length))
    ids <- paste(r$id, seq_along(o)-1L, sep = ":")
    indices <- match(ids, paste(ref$id, ref$index, sep = ":"))
    stopifnot(!anyNA(indices), identical(bits(o), unname(ref$bits[indices])))
    filas[[i]] <- data.frame(id = r$id, index = seq_along(o)-1L, bits = bits(o), stringsAsFactors = FALSE)
    cat(r$id, "PASS R-FFI\n")
}
res <- do.call(rbind, filas)
stopifnot(nrow(res) == nrow(ref), setequal(paste(res$id,res$index),paste(ref$id,ref$index)))
write.table(res, salida, sep = ",", quote = FALSE, row.names = FALSE, col.names = TRUE)
cat(sprintf("PASS R-FFI: %d casos; %d valores bit a bit; %d operaciones\n", nrow(banco), nrow(res), length(unique(banco$op))))
