#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
export NA_VALIDATE_R=1 NA_COMPARE_SPECTRAL=1 OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1
sh scripts/validar_D.sh
out="$PWD/build-evidence"
export VMAR_NUMALG_LIBRARY_PATH="$(find "$out/install" -type f \( -name libvmar_numalg.so -o -name libvmar_numalg.dylib \) | head -n 1)"
test -f "$VMAR_NUMALG_LIBRARY_PATH"
site=$(mktemp -d "$out/H-python.XXXXXX")
python3 -m pip install --no-index --no-deps --target "$site" distribution/python/vmar_numalg-1.3.0-py3-none-any.whl
export PYTHONPATH="$site" PYTHONDONTWRITEBYTECODE=1
python3 reference/H/oracle.py > "$out/NA_H.csv"
python3 - "$out/NA_H.csv" <<'PY'
import csv,sys
r=list(csv.DictReader(open(sys.argv[1])))
assert len(r)==198 and sum(x['limit']=='expected' for x in r)==12
print("NA-H: 186 comparaciones y 12 rechazos esperados")
PY
sh scripts/validar_diferencial.sh
python3 benchmarks/scale_h.py > "$out/NA_H_scale.csv"
echo "Validación 1.3.0 finalizada. Revise build-evidence/R_00check.log y build-evidence/NA_H.csv"
