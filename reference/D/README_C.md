# vMAR.NumAlg — MP-F2-C · 0.3.0-dev
Biblioteca independiente de álgebra numérica de la Filosofía DSNeuralRNAS, Rubén Alexander More Valencia. Motor propio C23, libc/libm. A-HF1 y B preservados; C implementa Jacobi simétrico, SVD unilateral, rango, pseudoinversa, mínimos cuadrados de norma mínima, espacios fundamentales y regularización Tikhonov. 44 funciones operacionales. FFI estable, publicación, Schur general y adopción por otros motores permanecen pendientes.

## macOS / CLion
Conservar B validado en su carpeta actual. Extraer la distribución C en una carpeta nueva, por ejemplo `~/Desktop/vMAR_Proyecto/MP-F2-C/vMAR.NumAlg`. Abrir CMakeLists.txt en CLion. No reutilizar el build cache de B.

```sh
cd "$HOME/Desktop/vMAR_Proyecto/MP-F2-C/vMAR.NumAlg"
shasum -a256 -c SHA256SUMS
source "$HOME/Downloads/NA-F1-B/.venv/bin/activate"
NA_EXTERNAL_B=1 NA_EXTERNAL_C=1 sh scripts/verificar_oraculos_C.sh
export MACOSX_DEPLOYMENT_TARGET=15.7
NA_RUN_BENCH=0 NA_RUN_BENCH_C=0 NA_COMPARE_SCIPY=1 NA_COMPARE_SPECTRAL=1 CC=clang sh scripts/validar.sh
echo "Código de salida: $?"
```
Los bancos externos requieren NumPy/SciPy para su reproducción, no para ejecutar el motor. Código de salida 0 indica que los controles activados terminaron. Esperar 13/13 Release, 13/13 ASan/UBSan, 2.256 comprobaciones nativas, 44 símbolos, consumidores A/B/C 10/15/13 casos y 1.084 contrastes espectrales. Si hay Rscript se ejecutan automáticamente A/B/C; si no, usar RStudio.

## RStudio
```r
setwd("~/Desktop/vMAR_Proyecto/MP-F2-C/vMAR.NumAlg")
stopifnot(file.exists("build-evidence/consumidor_C.csv"))
Sys.setenv(NUMALG_CSV=file.path(getwd(),"build-evidence/consumidor.csv"),NUMALG_B_CSV=file.path(getwd(),"build-evidence/consumidor_B.csv"),NUMALG_C_CSV=file.path(getwd(),"build-evidence/consumidor_C.csv"))
source("reference/contraste_R.R",encoding="UTF-8")
source("reference/contraste_B_R.R",encoding="UTF-8")
source("reference/contraste_C_R.R",encoding="UTF-8")
```
Esperado 10/10, 15/15, 13/13. Sólo CSV frescos en build-evidence certifican la ejecución local; evidence/C_linux conserva evidencia histórica Linux.

## Mantisa binary64 y rendimiento separado
```sh
NA_COMPARE_SPECTRAL=1 CC=clang sh scripts/validar_mantisa64.sh
NA_BENCH_C_MAX=32 ./build-evidence/release/numalg_bench_C > build-evidence/benchmark_C.csv
wc -l build-evidence/benchmark_C.csv
```
La compilación forzada utiliza mantisa double y exponente separado, sin necesitar rango extendido de long double. Para el benchmark 8 y 32 se esperan 21 líneas incluido encabezado; 128 o 256 pueden habilitarse con NA_BENCH_C_MAX, con mayor coste. Los benchmarks A/B pueden reejecutarse con NA_RUN_BENCH=1 y NA_BENCH_MAX=256; no son obligatorios para repetir la regresión matemática. Si falla una compilación, validar.sh muestra el final del LOG correspondiente. Los resultados locales se almacenan en build-evidence, fuera del manifiesto histórico.

## Documentación
- docs/CONTRATOS_C.md: API, estados, workspace, criterios.
- docs/ALGORITMO_C.md: Jacobi, SVD y representación escalada.
- docs/VALIDACION_C.md: resultados y pendientes.
- docs/RECUPERACION_C.md: procedencia, referencias y repositorios.
- docs/CONTRATOS_A.md, CONTRATOS_B.md y D01/D04/D08: contratos anteriores preservados.
- reference/C: fuentes históricas originales; reference/contrast_C.py: contrastación de C23 mediante ctypes de prueba, no FFI pública.
- evidence/C_linux: logs y CSV reproducibles.
