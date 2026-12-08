# vMAR.NumAlg — MP-F2-B · 0.2.0-dev

Biblioteca candidata independiente Numerical Algebra de la Filosofía DSNeuralRNAS. Autor del proyecto: Rubén Alexander More Valencia. C23 propio, libc/libm; sin BLAS/LAPACK/R/Python como dependencias de ejecución. A-HF1 preservado y B implementado: 35 funciones públicas. C (SVD, pseudoinversa, espectros), FFI estable, publicación y ABI permanecen pendientes.

## macOS / CLion

Utilizar una carpeta nueva para no sobrescribir A-HF1 validado ni reutilizar el build cache de otra ruta. Por ejemplo, descomprimir el ZIP en `~/Desktop/vMAR_Proyecto/MP-F2-B/` y abrir `vMAR.NumAlg/CMakeLists.txt` en CLion.

```sh
cd "$HOME/Desktop/vMAR_Proyecto/MP-F2-B/vMAR.NumAlg"
shasum -a 256 -c SHA256SUMS
sh scripts/verificar_oraculos_B.sh
export MACOSX_DEPLOYMENT_TARGET=15.7
CC=clang sh scripts/validar.sh
echo "Código de salida: $?"
```

CMake >=3.21 con soporte C23, Clang/AppleClang, Python 3.13 estándar para oráculos. R opcional en script; obligatorio para completar contraste local. El script muestra fallos de compilación y conserva logs. Release y Debug ASan/UBSan ejecutan 10 suites. Se instalan ambos consumidores, generan `build-evidence/consumidor.csv` y `consumidor_B.csv`, inspeccionan símbolos y ejecutan Hilbert. Se incluye banco rendimiento A y B. Por defecto `NA_BENCH_MAX=256`, `NA_BENCH_DIAG_MAX=32`; se puede ampliar diagnóstico a 256 explícitamente. El benchmark puede ser costoso en dimensiones altas, QR recalcula normas y productos exactos; no se fija objetivo de velocidad. `NA_RUN_BENCH=0` omite sólo el benchmark y deja gate local de rendimiento pendiente. `NA_BENCH_MAX=32` permite una medición reducida explícita, no equivale a cuadrícula completa. En macOS Intel las suites de A incluyen FTZ/DAZ; en arquitecturas sin SSE puede haber SKIP de CT-A25; no declarar 30/30 si se omite.

## Comparación externa opcional con el entorno ya disponible de NA-F1-B

```sh
source "$HOME/Downloads/NA-F1-B/.venv/bin/activate"
NA_EXTERNAL_B=1 sh scripts/verificar_oraculos_B.sh
NA_COMPARE_SCIPY=1 CC=clang sh scripts/validar.sh
```

No se requiere NumPy/SciPy para ejecutar la biblioteca, consumidores ni contrastes racionales. Estas variables habilitan sólo el banco externo histórico y comparación pareada externa. Hilbert siempre consume los datos sellados, no genera RHS nuevos. `reference/B` conserva los 47 casos originales; 45 aplicables al motor, 2 determinante singular contextuales.

## RStudio

Ejecutar desde la misma copia recién validada; evitar apuntar a `evidence/A_historico` o `evidence/B_linux`, que son resultados históricos. Si Rscript está disponible, el script ya ejecuta ambos contrastes; en RStudio:

```r
setwd('~/Desktop/vMAR_Proyecto/MP-F2-B/vMAR.NumAlg')
stopifnot(file.exists('build-evidence/consumidor.csv'),
          file.exists('build-evidence/consumidor_B.csv'))
Sys.setenv(NUMALG_CSV=file.path(getwd(),'build-evidence/consumidor.csv'),
           NUMALG_B_CSV=file.path(getwd(),'build-evidence/consumidor_B.csv'))
source('reference/contraste_R.R', encoding='UTF-8')
source('reference/contraste_B_R.R', encoding='UTF-8')
```

Resultados esperados: A 10/10 casos, B 15/15 casos y 44 valores. No se requiere paquete R adicional. Si falta CSV, inspeccionar `build-evidence/*.log` y código de salida del script.

## API y evidencia

`#include <vmar_numalg/numalg.h>`; `find_package(vmar_numalg CONFIG REQUIRED)` y `target_link_libraries(mi_programa PRIVATE vmar::vmar_numalg)`. A: operaciones exactas elementales; B: factorizaciones y resolución, calidad y refinamiento. Ver `docs/CONTRATOS_B.md`, `docs/VALIDACION_B.md`, `docs/RECUPERACION_B.md`. `reference/A` y `reference/B` preservan fuentes de especificación. `evidence/B_linux` contiene pruebas ejecutadas de esta candidatura; `build-evidence` es el directorio local mutable y queda fuera del manifiesto. Los consumidores instalados son C23, no interfaces FFI públicas estables. Las 10 suites comprenden 1952 comprobaciones por ejecución, 1294 regresión A y 658 B. La repetición bajo ASan/UBSan no se cuenta como nuevos casos. No modificar repositorios existentes ni declarar cierre científico de B hasta reproducción y ratificación.
