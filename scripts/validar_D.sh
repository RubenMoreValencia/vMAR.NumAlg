#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
ROOT=$(pwd); OUT="$ROOT/build-evidence"; mkdir -p "$OUT"
runlog(){ log=$1; shift; if "$@" > "$log" 2>&1; then :; else code=$?; printf '\nERROR (%s): %s\n' "$code" "$log" >&2; tail -n 80 "$log" >&2; return "$code"; fi; }
: "${NA_RUN_BENCH:=0}"; : "${NA_RUN_BENCH_C:=0}"; export NA_RUN_BENCH NA_RUN_BENCH_C
CC=${CC:-clang}; export CC
: "${CMAKE_BUILD_PARALLEL_LEVEL:=4}"; export CMAKE_BUILD_PARALLEL_LEVEL
# Single-threaded external reference kernels; NumAlg does not use BLAS.
export OPENBLAS_NUM_THREADS="${NA_BLAS_THREADS:-1}" OMP_NUM_THREADS="${NA_BLAS_THREADS:-1}"
sh scripts/validar.sh
LIB=$(find "$OUT/install" -type f \( -name libvmar_numalg.so -o -name libvmar_numalg.dylib \) | head -n 1)
[ -n "$LIB" ]
export VMAR_NUMALG_LIBRARY_PATH="$LIB"
# Install the pure-Python wheel in a new private target; do not mutate the user's environment.
PY_SITE=$(mktemp -d "$OUT/python-site.XXXXXX")
runlog "$OUT/Python_install.log" python3 -m pip install --no-index --no-deps --target "$PY_SITE" distribution/python/vmar_numalg-1.3.0-py3-none-any.whl
export PYTHONPATH="$PY_SITE"
export PYTHONDONTWRITEBYTECODE=1
runlog "$OUT/Python_origin.log" python3 -c 'import pathlib,vmar_numalg,os; p=pathlib.Path(vmar_numalg.__file__).resolve(); assert p.is_relative_to(pathlib.Path(os.environ["PYTHONPATH"]).resolve()); print(p);print(vmar_numalg.__version__)'
runlog "$OUT/Python_tests.log" python3 -m unittest discover -s bindings/python/tests -v
runlog "$OUT/Python_lqr.log" python3 examples/python/lqr.py
cat "$OUT/Python_lqr.log"
tail -n 4 "$OUT/Python_tests.log"
runlog "$OUT/Python_ffi.log" python3 reference/D/contraste_D_python.py "$OUT/ffi_direct.csv" "$OUT/ffi_Python.csv"
tail -n 1 "$OUT/Python_ffi.log"
# Reproducible composition: separately build pinned scientific consumers.
runlog "$OUT/composition_provenance.log" python3 tools/verificar_composicion.py
cat "$OUT/composition_provenance.log"
runlog "$OUT/composition_config.log" cmake -S experiments -B "$OUT/composition" -DCMAKE_PREFIX_PATH="$OUT/install" -DCMAKE_C_COMPILER="$CC" -DCMAKE_BUILD_TYPE=Release
runlog "$OUT/composition_build.log" cmake --build "$OUT/composition"
runlog "$OUT/composition_C23.csv" "$OUT/composition/compose_D"
runlog "$OUT/composition_Python.log" python3 experiments/compose_D.py "$OUT/composition_C23.csv" "$OUT/composition_Python.csv"
cat "$OUT/composition_Python.log"
if [ "${NA_VALIDATE_R:-0}" = 1 ]; then
 sh scripts/validar_R.sh
else
 echo 'Gate paquete R NO ejecutado: ejecutar NA_VALIDATE_R=1 o sh scripts/validar_R.sh.'
fi
printf 'vMAR.NumAlg 1.3.0: controles solicitados completados; evidencia %s\n' "$OUT"
