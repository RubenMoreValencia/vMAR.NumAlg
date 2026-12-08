#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
ROOT=$(pwd)
OUT="$ROOT/build-evidence/paired-local"
mkdir -p "$OUT"
CC=${CC:-clang}
: "${NA_BENCH_MAX:=32}"; : "${NA_BENCH_DIAG_MAX:=32}"; : "${NA_BENCH_C_MAX:=32}"
export NA_BENCH_MAX NA_BENCH_DIAG_MAX NA_BENCH_C_MAX
for config in base optA; do
    case "$config" in base) historical=ON;; optA) historical=OFF;; esac
    cmake -S . -B "$OUT/$config" -DCMAKE_C_COMPILER="$CC" -DCMAKE_BUILD_TYPE=Release -DNA_REFERENCE_EXACT="$historical"
    cmake --build "$OUT/$config" --parallel 4
    "$OUT/$config/numalg_bench" > "$OUT/benchmark_A_$config.csv"
    "$OUT/$config/numalg_bench_B" > "$OUT/benchmark_B_$config.csv"
    "$OUT/$config/numalg_bench_C" > "$OUT/benchmark_C_$config.csv"
done
python3 tools/comparar_benchmarks.py "$OUT"
printf 'Mediciones pareadas generadas en %s\n' "$OUT"
