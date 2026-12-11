#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
ROOT=$(pwd); OUT="$ROOT/build-evidence"; mkdir -p "$OUT"
: "${VMAR_NUMALG_LIBRARY_PATH:=$(find "$OUT/install" -type f \( -name libvmar_numalg.so -o -name libvmar_numalg.dylib \) 2>/dev/null | head -n 1)}"
[ -f "$VMAR_NUMALG_LIBRARY_PATH" ] || { echo 'Ejecute antes scripts/validar_D.sh.' >&2; exit 1; }
export VMAR_NUMALG_LIBRARY_PATH
PY_SITE=$(mktemp -d "$OUT/ad-python.XXXXXX")
python3 -m pip install --no-index --no-deps --target "$PY_SITE" distribution/python/vmar_numalg-1.3.0-py3-none-any.whl
export PYTHONPATH="$PY_SITE" PYTHONDONTWRITEBYTECODE=1 OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1
python3 -m unittest discover -s bindings/python/tests -v
python3 examples/python/diferencial.py
python3 reference/NA12/study.py "$OUT/NA12_study.csv"
python3 reference/structured_oracle.py "$OUT/NA12_structured.csv"
python3 reference/NA12/benchmark.py "$OUT/NA12_benchmark.csv"
# Expected spectral exceptions are explicit, not counted as successes.
python3 - "$OUT/NA12_structured.csv" <<'PY'
import csv,sys
with open(sys.argv[1]) as f: rows=list(csv.DictReader(f))
assert len(rows)==304
bad={r['case']:r['status'] for r in rows if r['status']!='PASS'}
assert bad=={'deficient_rank9':'ERR_NO_CONVERGENCE','deficient_pinv9':'ERR_NO_CONVERGENCE'},bad
print('Known spectral exceptions verified; 302/304 PASS')
PY
