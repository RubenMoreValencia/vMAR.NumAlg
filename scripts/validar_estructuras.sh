#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
ROOT=$(pwd); OUT="$ROOT/build-evidence"
mkdir -p "$OUT"
: "${VMAR_NUMALG_LIBRARY_PATH:=$(find "$OUT/install" "$ROOT/stage" -type f \( -name libvmar_numalg.so -o -name libvmar_numalg.dylib \) 2>/dev/null | head -n 1)}"
[ -f "$VMAR_NUMALG_LIBRARY_PATH" ] || { echo 'Instale primero el motor mediante scripts/validar_D.sh o CMake en stage.' >&2; exit 1; }
export VMAR_NUMALG_LIBRARY_PATH
PY_SITE=$(mktemp -d "$OUT/structured-python.XXXXXX")
python3 -m pip install --no-index --no-deps --target "$PY_SITE" distribution/python/vmar_numalg-1.3.0-py3-none-any.whl
export PYTHONPATH="$PY_SITE" PYTHONDONTWRITEBYTECODE=1 OPENBLAS_NUM_THREADS=1
python3 -m unittest discover -s bindings/python/tests -v
python3 examples/python/estructuras.py
# External references require NumPy; no external solver in the operational package.
python3 reference/structured_oracle.py "$OUT/structured.csv"
