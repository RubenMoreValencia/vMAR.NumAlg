#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
ROOT=$(pwd)
sh scripts/verificar_oraculos_C.sh
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
# Only copy the generated protocol/bank and tools, not local build outputs.
for f in tools/generar_ffi.py tools/generar_banco_D.py src/ffi_layout.inc src/ffi_run.inc docs/FFI_OPERATIONS.csv bindings/python/src/vmar_numalg/_ops.py bindings/R/R/operaciones.R reference/D/ffi_bank.tsv tests/ffi_bank.inc
 do mkdir -p "$TMP/$(dirname "$f")"; cp "$f" "$TMP/$f"; done
python3 "$TMP/tools/generar_ffi.py"
python3 "$TMP/tools/generar_banco_D.py"
for f in src/ffi_layout.inc src/ffi_run.inc docs/FFI_OPERATIONS.csv bindings/python/src/vmar_numalg/_ops.py bindings/R/R/operaciones.R reference/D/ffi_bank.tsv tests/ffi_bank.inc
 do cmp "$ROOT/$f" "$TMP/$f"; done
cmp reference/D/ffi_bank.tsv bindings/R/inst/extdata/ffi_bank.tsv
python3 tools/verificar_composicion.py
echo 'FFI D: catálogo y banco 52 casos/230 valores regenerados idénticos.'
