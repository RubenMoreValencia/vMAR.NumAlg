# NA-AD-01 — Evidencia de la versión 1.2.0

Base 1.1.0: manifiesto original 421/421; commit oficial `17354ddd508e7dfa7843eb9b082df02ee26ec022`. Se consultaron los nueve repositorios; sin cambios frente a la auditoría anterior. Los blobs del README, `src/exact.c` y `src/linear.c` del ZIP original coinciden con los consultados en GitHub. Los 19/21 archivos históricos de `src/` e `include/` son idénticos; dos fueron modificados (`linear.c` y `numalg.h`) y dos incorporados (`differential.c`, `differential.h`). No cambia la implementación del acumulador exacto, SVD ni FFI v1. Véase `evidence/NA_AD_01/core_comparison.tsv`.

## Controles ejecutados en Linux

| Control | Resultado |
|---|---|
| CTest Release / ASan+UBSan | 17/17 y 17/17 |
| Acumulador exacto | 262144 transiciones; 4096 redondeos; 2521 raíces |
| Símbolos públicos | 52/52 (47 históricos + 5 aditivos) |
| Python wheel 1.2.0 instalado | 68/68 pruebas |
| C23–FFI–Python | 52 casos, 230 valores bit a bit; CSV históricos idénticos a 1.1.0 |
| Hilbert | 9 estados históricos idénticos |
| C23–Python composición | 5/5 casos; 79 valores bit a bit |
| Contraste espectral | 1084/1084 aplicables |
| NA12-E01–E06 | 528/528 contrastes independientes |
| Banco estructurado NA-CX-01 reproducido | 302/304; dos ERR_NO_CONVERGENCE conocidos |
| C23 y Python ejemplos instalados | PASS |
| R/RStudio, macOS 1.2.0 | Pendientes; roxygen/testthat incluidos, no Rscript local |

E01: 120 productos exactos contrastados contra fracciones racionales y camino por bloques. E02: Lorenz (mismo punto de referencia salvo redondeo de z) coincide con la derivada analítica de la expresión implementada; expresión trigonométrica de ejemplo diferente de la del investigador (no se recuperó su código). E03: 30 casos, direcciones agrupadas vs escalares y J·V analítico. E04: 30 sistemas bien condicionados por construcción, múltiples RHS y tangentes, comparación con NumPy, residuos y camino por bloques. E05: 30 QR rectangulares y flujo lineal de espectro conocido. Exponentes sintéticos 0.029999999999999503, −0.0019999999999998994, −0.035000000000000024; discrepancia Liouville 4.163336342344337e−16. No es certificación de Lyapunov en datos reales. E06: composición de ejemplo Euler implícito/Newton en x'=-x, y'=-1000(y-tanh x); referencia independiente Radau SciPy. Errores al tiempo 1: 0.011963938081455428, 0.006047463092626839 y 0.0030404179961264085 con h=.05,.025,.0125. También un paso Tikhonov con referencia independiente. No se integra todavía un solver stiff general en el núcleo ni se afirma una bifurcación hidrológica.

## NA12-E07: coste y memoria

Mediana de 9 mediciones, 3 calentamientos por configuración; Python instalado, mismo motor y datos, rutas explícitas por bloques 1.1 frente a nuevas rutas 1.2. Tiempos incluyen preparación Python y FFI; no son un benchmark puro C23. Cuatro RHS, n=8,32,64,128. La tabla registra la ejecución final instalada, no el máximo de las repeticiones exploratorias.

| Op | n | Bloques ms | Directo ms | aceleración | bytes FFI antiguos (pico por solicitud) | bytes nuevos |
|---|---:|---:|---:|---:|---:|---:|
| GEMM dual | 8 | .134247 | .086292 | 1.56× | 4096 | 2560 |
| solve dual | 8 | .881448 | .964640 | 0.91× | 34816 | 15424 |
| GEMM dual | 32 | 2.151082 | .970595 | 2.22× | 40960 | 22528 |
| solve dual | 32 | 5.948624 | 3.143164 | 1.89× | 391456 | 125440 |
| GEMM dual | 64 | 4.806980 | 3.116473 | 1.54× | 147456 | 77824 |
| solve dual | 64 | 22.718818 | 11.838881 | 1.92× | 1503008 | 429824 |
| GEMM dual | 128 | 33.116027 | 18.188328 | 1.82× | 557056 | 286720 |
| solve dual | 128 | 81.407197 | 23.239716 | 3.50× | 5888800 | 1579264 |

Los productos coinciden exactamente; máximo desacuerdo absoluto entre soluciones duales de estos ocho escenarios 1.3877787807814457e−17. Las dimensiones máximas consultables sin asignación (p=4) pasan de 2892 a 4090 para GEMM y de 871 a 1740 para solve. **No se ejecutaron factorizaciones a las dimensiones máximas consultadas.** El cálculo antiguo se obtiene del contrato FFI v1; el nuevo del layout de la extensión. El pico por solicitud no incluye simultaneidad de objetos retenidos por el consumidor, Python/R, ni RSS. Reducción de buffers contabilizados en solve n=128: 73,18%. La cota de 256 MiB permanece.

Tangentes tanh: 256 elementos, 32 direcciones fijas; bloques 1,4,8,16,32. En esta ejecución las medianas fueron 6.279, 2.667, 5.336, 3.494, 5.047 ms; no se observa mejora monótona. La agrupación de 4 redujo 32 llamadas a 8, con recursos 12288→30720 bytes por llamada. Las direcciones diferenciales totales siguen siendo 32. Las muestras de rendimiento son sensibles a equipo/carga; no se impone una configuración universal. Se conserva la regresión en solve n=8.

Los CSV y logs crudos se encuentran en `evidence/NA_AD_01/`. Reproducción: ejecutar `scripts/validar_D.sh` con referencias externas y `scripts/validar_diferencial.sh`. El caso `deficient9` permanece explícitamente fuera de éxito. No se ejecutó nuevo perfil mantisa64 ni benchmarks históricos A/B/C; se preservan sus evidencias anteriores. La nueva integración R requiere el control del investigador con `scripts/validar_R.sh`. Colab no ejecutado. No se ha modificado el remoto.
