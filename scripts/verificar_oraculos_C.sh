#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
sh scripts/verificar_oraculos_B.sh
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
(cd reference/C && shasum -a256 -c SHA256SUMS)
if [ "${NA_EXTERNAL_C:-0}" = 1 ]; then
 cp -R reference/C "$TMP/C"
 (cd "$TMP/C" && python3 banco.py)
else
 echo 'Banco externo C histórico preservado; reproducción opcional NA_EXTERNAL_C=1.'
fi
