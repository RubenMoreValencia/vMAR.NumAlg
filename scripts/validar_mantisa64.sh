#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
ROOT=$(pwd)
OUT="$ROOT/build-evidence/mantisa64"
mkdir -p "$OUT"
if [ "$(uname -s)" = Darwin ]; then
 : "${MACOSX_DEPLOYMENT_TARGET:=15.7}"
 export MACOSX_DEPLOYMENT_TARGET
fi
CC=${CC:-clang}
runlog(){ log=$1; shift; if "$@" > "$log" 2>&1; then :; else code=$?; tail -n 60 "$log" >&2; return "$code"; fi; }
runlog "$OUT/config.log" cmake -S . -B "$OUT/build" -DCMAKE_C_COMPILER="$CC" -DCMAKE_BUILD_TYPE=Release -DNA_SPECTRAL_BINARY64_MANTISSA=ON
runlog "$OUT/build.log" cmake --build "$OUT/build"
runlog "$OUT/ctest.log" ctest --test-dir "$OUT/build" -V
grep -E '[0-9]+/[0-9]+ PASS|100% tests passed' "$OUT/ctest.log"
LIB=$(find "$OUT/build" -type f \( -name libvmar_numalg.so -o -name libvmar_numalg.dylib \) | head -n 1)
[ -n "$LIB" ]
if [ "${NA_COMPARE_SPECTRAL:-0}" = 1 ]; then
 runlog "$OUT/contraste_C_python.log" python3 reference/contrast_C.py "$LIB" "$OUT"
 cat "$OUT/contraste_C_python.log"
fi
printf 'Perfil mantisa binary64 separado del exponente: controles completados. %s\n' "$OUT"
