# Recibo de validación macOS · vMAR.NumAlg 1.3.0

Registro de ejecución de RStudio del 10 de diciembre de 2026, entregado por el investigador. Se omite la ruta local del equipo.

| Control | Resultado |
|---|---:|
| CTest Release | 18/18, 0 fallos |
| CTest ASan/UBSan | 18/18, 0 fallos |
| Símbolos instalados | 55/55, incluidos los tres NA-H |
| Consumidores C instalados A/B/C | 10/10, 15/15 y 13/13 |
| Python | 73/73 pruebas |
| R | `R CMD check: Status: OK` |
| API NA-H en R | 8/8 operaciones contrastadas |
| Oráculo NA-H | 186 contrastes numéricos; 12 rechazos esperados |
| Regresión NA-AD-01 | 528/528 contrastes |
| Contrastes espectrales históricos | 1084/1084 |
| Banco estructurado histórico | 302/304; dos no convergencias conocidas de `deficient9` |
| FFI histórica | 52 casos y 230 valores idénticos bit a bit |
| Composición científica Python y R | 5/5 experiencias y 79 valores idénticos bit a bit por lenguaje |

El ejemplo CARE recuperó K=[1, √3], residuo 7,11×10⁻¹⁷ y margen 0,8660254. El ejemplo DARE devolvió residuo 6,12×10⁻¹⁷ y margen 0,0829254.

`NA_RUN_BENCH=0` y `NA_RUN_BENCH_C=0` omitieron los bancos locales de rendimiento en esta ejecución. Los resultados de rendimiento incluidos en el informe proceden del banco Linux preparado por separado.
