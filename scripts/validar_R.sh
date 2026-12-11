#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
ROOT=$(pwd)
OUT="$ROOT/build-evidence"
mkdir -p "$OUT"
runlog(){ log=$1; shift; if "$@" > "$log" 2>&1; then :; else code=$?; printf '\nERROR (%s): %s\n' "$code" "$log" >&2; tail -n 80 "$log" >&2; return "$code"; fi; }
command -v R >/dev/null 2>&1 && command -v Rscript >/dev/null 2>&1 || { echo 'R/Rscript no disponibles: gate R pendiente.' >&2; exit 1; }
: "${VMAR_NUMALG_LIBRARY_PATH:=$(find "$OUT/install" -type f \( -name libvmar_numalg.so -o -name libvmar_numalg.dylib \) | head -n 1)}"
[ -f "$VMAR_NUMALG_LIBRARY_PATH" ] && [ -f "$OUT/ffi_direct.csv" ] && [ -f "$OUT/composition_C23.csv" ] || { echo 'Ejecute primero scripts/validar_D.sh con NA_VALIDATE_R=0.' >&2; exit 1; }
export VMAR_NUMALG_LIBRARY_PATH
Rscript --vanilla -e 'stopifnot(requireNamespace("roxygen2",quietly=TRUE),requireNamespace("testthat",quietly=TRUE)); cat("roxygen2 y testthat disponibles\n")'
WORK=$(mktemp -d "$OUT/R-work.XXXXXX")
cp -R bindings/R "$WORK/vmar.numalg"
mkdir -p "$OUT/R-library"
RLIB="$OUT/R-library"
export R_LIBS="$RLIB${R_LIBS:+:$R_LIBS}"
# The sealed NAMESPACE and Rd files are candidates, not roxygen2 output.
# Regenerate only in the temporary source tree; retain the sealed originals.
cp "$WORK/vmar.numalg/NAMESPACE" "$WORK/NAMESPACE.expected"
rm -f "$WORK/vmar.numalg/NAMESPACE" "$WORK/vmar.numalg/man/na_abrir.Rd" "$WORK/vmar.numalg/man/na_dinamica.Rd" \
    "$WORK/vmar.numalg/man/na_algebra.Rd" "$WORK/vmar.numalg/man/na_espectral.Rd" \
    "$WORK/vmar.numalg/man/na_estructurada.Rd" "$WORK/vmar.numalg/man/na_diferencial.Rd" "$WORK/vmar.numalg/man/na_ffi.Rd" "$WORK/vmar.numalg/man/na_lineal.Rd"
runlog "$OUT/R_roxygen.log" Rscript --vanilla -e 'a<-commandArgs(TRUE);p<-a[1];roxygen2::roxygenise(p);exports<-function(f){d<-trimws(readLines(f));sort(d[startsWith(d,"export(")])};d<-exports(file.path(p,"NAMESPACE"));stopifnot(length(d)==52L,identical(d,exports(a[2])));cat("roxygen2: 52 exports\n")' "$WORK/vmar.numalg" "$WORK/NAMESPACE.expected"
# Build and check a freshly generated source package, without modifying the sealed tree.
(cd "$WORK" && runlog "$OUT/R_build.log" R CMD build --no-build-vignettes vmar.numalg)
TARBALL="$WORK/vmar.numalg_1.3.0.tar.gz"
[ -f "$TARBALL" ]
runlog "$OUT/R_install.log" R CMD INSTALL --library="$RLIB" "$TARBALL"
CHECK_STATUS=0
(cd "$WORK" && runlog "$OUT/R_check.log" R CMD check --no-manual --no-build-vignettes "$TARBALL") || CHECK_STATUS=$?
if [ -f "$WORK/vmar.numalg.Rcheck/00check.log" ]; then
    cp "$WORK/vmar.numalg.Rcheck/00check.log" "$OUT/R_00check.log"
fi
[ "$CHECK_STATUS" -eq 0 ] || exit "$CHECK_STATUS"
# R CMD check can return success with warnings; do not label those as a closed gate.
if ! grep -Eq '^Status: OK[[:space:]]*$' "$WORK/vmar.numalg.Rcheck/00check.log"; then tail -n 35 "$WORK/vmar.numalg.Rcheck/00check.log" >&2; exit 1; fi
cp "$WORK/vmar.numalg.Rcheck/00check.log" "$OUT/R_00check.log"
cp "$TARBALL" "$OUT/"
cat "$OUT/R_00check.log" | tail -n 8
runlog "$OUT/R_ffi.log" Rscript --vanilla reference/D/contraste_D_R.R "$OUT/ffi_direct.csv" "$OUT/ffi_R.csv"
tail -n 1 "$OUT/R_ffi.log"
runlog "$OUT/R_composition.log" Rscript --vanilla experiments/compose_D.R "$OUT/composition_C23.csv" "$OUT/composition_R.csv" "$ROOT/reference/D/hilbert_input.tsv"
tail -n 1 "$OUT/R_composition.log"
echo "Gate R ejecutado; conserve R_00check.log (incluye NOTES si existen). Paquete: $OUT/vmar.numalg_1.3.0.tar.gz"
runlog "$OUT/R_NA_H.log" Rscript --vanilla reference/H/contraste.R
cat "$OUT/R_NA_H.log"
