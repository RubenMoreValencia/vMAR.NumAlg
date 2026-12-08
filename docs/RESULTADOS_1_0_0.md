# Resultados de MP-F2-Final — vMAR.NumAlg 1.0.0

La línea base es D-HF2, reconstruida desde el candidato D y sus dos correcciones documentales/Unicode. OPT-A conserva el acumulador denso permanente y materializa hasta cinco bloques temporales del producto. OPT-B ensayó un recorrido matricial de cuatro columnas; se descartó porque no mejoró OPT-A en GEMM. Se conservan `OPT_A.patch`, `OPT_B.patch` y las fuentes históricas de las variantes en `evidence/Final_linux`.

## Comparación pareada

Entorno registrado: Linux x86_64, Clang 17, CMake 3.31.6, Python 3.13.5. Cinco calentamientos y veinte repeticiones; medianas y p95 en segundos. Las tablas de abajo se derivan de `paired_A.csv`, `paired_B.csv` y `paired_C.csv`.

| Operación | Tamaño | Base (ms) | OPT-A (ms) | Base / OPT-A |
|---|---|---:|---:|---:|
| dot | 16384 | 1.048105 | 0.258572 | 4.0534 |
| norm2 | 16384 | 1.054741 | 0.207391 | 5.0858 |
| GEMM | 128×128 | 128.879626 | 38.514073 | 3.3463 |
| LU | 32×32 | 0.021943 | 0.027471 | 0.7988 |
| Cholesky | 32×32 | 2.235053 | 2.361079 | 0.9466 |
| QRCP alta | 64×32 | 4.508006 | 1.008045 | 4.4720 |
| QRCP ancha | 32×64 | 4.495057 | 1.108868 | 4.0537 |
| SVD cuadrada | 32×32 | 71.405893 | 46.372311 | 1.5398 |
| SVD alta | 64×32 | 120.450339 | 78.908531 | 1.5265 |
| SVD ancha | 32×64 | 124.585325 | 74.047550 | 1.6825 |

Los 57 pares (11 A, 26 B, 20 C) están disponibles íntegramente. `quality_fields_equal` registra la coincidencia de los indicadores emitidos en cada par; no certifica por sí solo la equivalencia de todas las salidas. Las mediciones secuenciales pueden depender de carga, cachés y entorno; no se ofrecen intervalos de confianza ni una comparación de velocidad contra solvers externos.

## Reproducción local sin reabrir el hito

Desde la raíz, ejecutar `sh scripts/benchmark_pareado.sh`. El script configura dos compilaciones, una con `NA_REFERENCE_EXACT=ON` (acumulador histórico, para experimentación) y otra con `OFF` (motor 1.0.0); nunca se debe distribuir como motor operacional la variante histórica. Los archivos generados se guardan en `build-evidence/paired-local/`. La dimensión máxima de B y C se limita por defecto a 32 para una primera comparación; `NA_BENCH_MAX`, `NA_BENCH_DIAG_MAX` y `NA_BENCH_C_MAX` permiten ampliarla. Los tiempos locales pueden diferir.

## Evidencias y límites

- Regresión nativa de 2348 comprobaciones y una suite adicional: 262144 transiciones exactas de acumulador, 4096 redondeos y 2521 raíces; 16/16 suites por configuración Release, sanitizadores y mantisa binary64.
- 1084 contrastes espectrales, 52 pruebas Python, 52 solicitudes FFI con 230 valores, cinco composiciones con 79 valores.
- Los CSV de FFI y nueve estados Hilbert coinciden entre D-HF2 y OPT-A.
- La exactitud de las operaciones que tienen contrato RN64 no se extiende a todos los factores iterativos. El rendimiento espectral de dimensiones mayores y coste sistemático de FFI quedan como experimentos versionables.
- Linux fue el entorno de validación de 1.0.0. El investigador verificó D-HF2 en macOS con R CMD check limpio, y sus mensajes de ejecución constituyen evidencia histórica, no un nuevo check de 1.0.0. Esta carpeta no incluye un tarball R 1.0.0 construido por R (se genera con `scripts/validar_R.sh`).

[CSV A](../evidence/Final_linux/paired_A.csv) · [CSV B](../evidence/Final_linux/paired_B.csv) · [CSV C](../evidence/Final_linux/paired_C.csv) · [Validación integral](../evidence/Final_linux/validacion_integral.log) · [Equivalencia entre versiones](../evidence/Final_linux/diferencial_versiones.log)
