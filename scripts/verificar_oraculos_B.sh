#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
ROOT=$(pwd)
sh scripts/verificar_oraculos.sh
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
python3 tests/generate_quality.py "$TMP/linear_quality_exact.c"
python3 tests/generate_division.py "$TMP/linear_division_exact.c"
python3 tests/generate_hilbert.py "$TMP/hilbert_inputs.h"
cmp tests/linear_quality_exact.c "$TMP/linear_quality_exact.c"
cmp tests/linear_division_exact.c "$TMP/linear_division_exact.c"
cmp benchmarks/hilbert_inputs.h "$TMP/hilbert_inputs.h"
echo 'B: 207 referencias de calidad, 193 cocientes racionales y datos sellados de Hilbert reproducidos.'
# Two additional triangular cases in the generated C file are analytical composites.
if [ "${NA_EXTERNAL_B:-0}" = 1 ]; then
 cp -R "$ROOT/reference/B" "$TMP/B"
 (cd "$TMP/B" && python3 banco.py)
else
 echo 'Banco externo B histórico: 47 casos preservados. Reproducción externa opcional: NA_EXTERNAL_B=1 (NumPy/SciPy).'
fi
