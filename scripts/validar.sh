#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
ROOT=$(pwd)
OUT="$ROOT/build-evidence"
mkdir -p "$OUT"
if [ "$(uname -s)" = Darwin ]; then
    : "${MACOSX_DEPLOYMENT_TARGET:=15.7}"
    export MACOSX_DEPLOYMENT_TARGET
fi
CC=${CC:-clang}
export CC
# Fail visibly, including on macOS compilation errors; preserve all log files.
runlog(){ log=$1; shift; if "$@" > "$log" 2>&1; then :; else code=$?; printf '\nERROR (%s). Log: %s\n' "$code" "$log" >&2; tail -n 60 "$log" >&2; return "$code"; fi; }
printf '%s\n' 'vMAR.NumAlg 1.3.0 (núcleo real preservado): compilación Release y regresión A-HF1 + B + C + FFI'
runlog "$OUT/config.log" cmake -S . -B "$OUT/release" -DCMAKE_C_COMPILER="$CC" -DCMAKE_BUILD_TYPE=Release
runlog "$OUT/build.log" cmake --build "$OUT/release"
runlog "$OUT/ctest_release.log" ctest --test-dir "$OUT/release" -V
grep -E '[0-9]+/[0-9]+ PASS|SKIP|100% tests passed' "$OUT/ctest_release.log"
printf '%s\n' 'vMAR.NumAlg 1.3.0 (núcleo real preservado): compilación con ASan + UBSan'
runlog "$OUT/config_sanitizers.log" cmake -S . -B "$OUT/sanitizers" -DCMAKE_C_COMPILER="$CC" -DNA_SANITIZE=ON -DCMAKE_BUILD_TYPE=Debug
runlog "$OUT/build_sanitizers.log" cmake --build "$OUT/sanitizers"
runlog "$OUT/ctest_sanitizers.log" ctest --test-dir "$OUT/sanitizers" -V
grep -E '[0-9]+/[0-9]+ PASS|SKIP|100% tests passed' "$OUT/ctest_sanitizers.log"
printf '%s\n' 'vMAR.NumAlg 1.3.0 (núcleo real preservado): instalación y consumidores independientes'
runlog "$OUT/install.log" cmake --install "$OUT/release" --prefix "$OUT/install"
runlog "$OUT/config_consumer.log" cmake -S examples/installed -B "$OUT/consumer" -DCMAKE_PREFIX_PATH="$OUT/install" -DCMAKE_C_COMPILER="$CC"
runlog "$OUT/build_consumer.log" cmake --build "$OUT/consumer"
runlog "$OUT/lqr.log" "$OUT/consumer/numalg_lqr"
cat "$OUT/lqr.log"
"$OUT/consumer/numalg_consumer" > "$OUT/consumidor.csv"
python3 tests/check_consumer.py "$OUT/consumidor.csv"
"$OUT/consumer/numalg_consumer_B" > "$OUT/consumidor_B.csv"
python3 tests/check_consumer_B.py "$OUT/consumidor_B.csv"
"$OUT/consumer/numalg_consumer_C" > "$OUT/consumidor_C.csv"
python3 tests/check_consumer_C.py "$OUT/consumidor_C.csv"
runlog "$OUT/ffi_consumer.log" "$OUT/consumer/numalg_consumer_D"
tail -n 1 "$OUT/ffi_consumer.log"
"$OUT/consumer/numalg_consumer_D" --csv > "$OUT/ffi_direct.csv"
LIB=$(find "$OUT/install" -type f \( -name libvmar_numalg.so -o -name libvmar_numalg.dylib \) | head -n 1)
if [ -z "$LIB" ]; then echo 'Biblioteca instalada no localizada' >&2; exit 1; fi
python3 tests/check_symbols.py "$LIB" > "$OUT/simbolos.log"
head -n 1 "$OUT/simbolos.log"
if [ "${NA_COMPARE_SPECTRAL:-0}" = 1 ]; then
 runlog "$OUT/contraste_C_python.log" python3 reference/contrast_C.py "$LIB" "$OUT"
 cat "$OUT/contraste_C_python.log"
else
 echo "Contraste espectral externo no ejecutado: NA_COMPARE_SPECTRAL=1 (NumPy/SciPy)."
fi
"$OUT/release/numalg_hilbert" > "$OUT/hilbert_native.csv"
if [ "${NA_COMPARE_SCIPY:-0}" = 1 ]; then
 python3 reference/compare_hilbert.py "$OUT/hilbert_native.csv" "$OUT/hilbert_comparison.csv" --scipy
else
 python3 reference/compare_hilbert.py "$OUT/hilbert_native.csv" "$OUT/hilbert_comparison.csv"
fi
"$OUT/release/numalg_adversarial" > "$OUT/adversarial.csv"
if command -v Rscript >/dev/null 2>&1; then
 runlog "$OUT/contraste_R.log" env NUMALG_CSV="$OUT/consumidor.csv" Rscript reference/contraste_R.R
 cat "$OUT/contraste_R.log"
 runlog "$OUT/contraste_B_R.log" env NUMALG_B_CSV="$OUT/consumidor_B.csv" Rscript reference/contraste_B_R.R
 cat "$OUT/contraste_B_R.log"
 runlog "$OUT/contraste_C_R.log" env NUMALG_C_CSV="$OUT/consumidor_C.csv" Rscript reference/contraste_C_R.R
 cat "$OUT/contraste_C_R.log"
else
 echo 'Rscript no disponible: contrastes A, B y C pendientes; ejecutar en RStudio.'
fi
if [ "${NA_RUN_BENCH:-1}" = 1 ]; then
 : "${NA_BENCH_MAX:=256}"
 : "${NA_BENCH_DIAG_MAX:=32}"
 export NA_BENCH_MAX NA_BENCH_DIAG_MAX
 printf 'Banco de rendimiento A y B: dimensión máxima B=%s; diagnósticos B=%s\n' "$NA_BENCH_MAX" "$NA_BENCH_DIAG_MAX"
 "$OUT/release/numalg_bench" > "$OUT/benchmark.csv"
 "$OUT/release/numalg_bench_B" > "$OUT/benchmark_B.csv"
 printf 'Banco B completado: %s filas, sin contar encabezado.\n' "$(($(wc -l < "$OUT/benchmark_B.csv")-1))"
else
 echo 'Banco de rendimiento omitido por NA_RUN_BENCH=0; gate local de rendimiento no completado.'
fi
if [ "${NA_RUN_BENCH_C:-1}" = 1 ]; then
 : "${NA_BENCH_C_MAX:=32}"
 export NA_BENCH_C_MAX
 printf 'Banco espectral C: dimensión base máxima=%s\n' "$NA_BENCH_C_MAX"
 runlog "$OUT/benchmark_C.csv" "$OUT/release/numalg_bench_C"
 printf 'Banco C completado: %s filas, sin contar encabezado.\n' "$(($(wc -l < "$OUT/benchmark_C.csv")-1))"
else
 echo 'Banco C omitido por NA_RUN_BENCH_C=0.'
fi
printf 'Controles C23 completados. Evidencia: %s\n' "$OUT"
