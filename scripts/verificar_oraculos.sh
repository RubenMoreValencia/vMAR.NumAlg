#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
root=$(pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
mkdir -p "$tmp/reference" "$tmp/tests"
cp -R reference/A "$tmp/reference/A"
cp tests/random_oracle.py tests/generate_fixtures.py "$tmp/tests/"
(cd "$tmp/reference/A" && python3 oraculo.py)
python3 "$tmp/tests/random_oracle.py"
python3 "$tmp/tests/generate_fixtures.py"
python3 "$tmp/tests/generate_fixtures.py" --random
for f in random_bank.json fixtures.c random_cases.c; do cmp "$root/tests/$f" "$tmp/tests/$f"; done
echo 'Banco histórico y 1200 referencias racionales adicionales reproducidos; fuentes C generadas idénticas.'
