#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
gcc --version | head -1
for modo in release san; do
 flags="-std=c23 -Wall -Wextra -Werror -pedantic -fno-fast-math -ffp-contract=off -Iinclude -Isrc"
 link=""
 if [ "$modo" = san ]; then flags="$flags -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer"; link="-no-pie"; export ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=1; else flags="$flags -O3 -DNDEBUG"; fi
 gcc $flags -shared -fPIC src/{numalg,exact,linear,spectral,ffi,differential,dynamics}.c -lm -o "$dir/libvmar_numalg.so"
 python3 tests/check_symbols.py "$dir/libvmar_numalg.so"
 for t in dynamics fixtures contracts random_cases frontiers linear_reference linear_contracts linear_workspace linear_quality_exact linear_division_exact linear_factor_bank spectral_contracts spectral_workspace spectral_bank ffi_reference ffi_contracts exact_equivalence differential_contracts; do
 files="tests/$t.c"
 case "$t" in
 frontiers) files="$files src/exact.c";;
 ffi_reference) files=examples/consumer_D.c;;
 exact_equivalence) files="$files tests/exact_reference_renamed.c src/exact.c";;
 esac
 gcc $flags $link $files -L"$dir" -Wl,-rpath,"$dir" -lvmar_numalg -lm -o "$dir/$t"
 (cd "$dir"; "./$t" > "$t.log") || { cat "$dir/$t.log"; exit 1; }
 echo "$modo $t OK"
 done
done
