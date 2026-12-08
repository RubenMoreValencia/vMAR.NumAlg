# MP-F2-B — Evidencia y dictamen de candidatura

## Ejecución real Linux

Versión candidata 0.2.0-dev; Clang 17, Release y Debug ASan/UBSan. `evidence/B_linux` contiene logs y CSV de esta ejecución. `evidence/A_historico` conserva las pruebas Linux originales de A (previas a HF1); no presentarlas como nueva ejecución. La evidencia macOS de A-HF1 fue aportada por el investigador y la de B está pendiente. Rscript no está instalado en el entorno de desarrollo actual.

| Suite | Comprobaciones | Resultado Release / ASan+UBSan |
|---|---:|---|
| fixtures | 52 | 52/52 |
| contracts | 30 | 30/30 |
| random_cases | 1200 | 1200/1200 |
| frontiers | 12 | 12/12 |
| linear_reference | 45 | 45/45 |
| linear_contracts | 50 | 50/50 |
| linear_workspace | 39 | 39/39 |
| linear_quality_exact | 207 | 207/207 |
| linear_division_exact | 195 | 195/195 |
| linear_factor_bank | 122 | 122/122 |
| **Total por ejecución** | **1952** | **1952/1952** |

A=1294 (regresión completa). B=658: 45 referencias aplicables de las 47 externas originales; 36 escenarios originales +14 fronteras/controles adicionales; 39 controles de workspace (13 operaciones × tres condiciones); 207 métricas exactas (7 estructuradas+200 generadas, cada caso comprueba ambos diagnósticos); 195 cocientes/expresiones (193 cocientes y 2 numeradores triangulares compuestos); 122 controles del banco de factores (20 matrices por grupo LU, Cholesky y QR, dos controles por matriz; dos fronteras adicionales). No se suman repeticiones bajo sanitizadores ni se cuentan las 1600 vistas internas de FF01 como casos independientes adicionales. Los dos D05a/b del logdet singular se mantienen contextuales; BC08 y control de pivote corroboran el rechazo operacional. Las tolerancias ordinarias históricas se conservan (1e-12); el banco de factores usa 100 max(m,n) u, incluyendo reconstrucción/ortogonalidad. Casos no representables controlan estados y atomicidad.

Adicional: 10/10 CTest Release y 10/10 ASan+UBSan; instalación `find_package`; exactamente 35 símbolos (20 A y 15 B); consumidor A 10/10 casos, 24 valores; consumidor B 15/15 casos, 44 valores. Los consumidores usan la biblioteca instalada. Las 25 referencias de R están preparadas sobre esos CSV, no ejecutadas aquí. Oráculos Python: regeneración de A, 1200 referencias, 207 diagnósticos, 193 cocientes y encabezado Hilbert idénticos; 47/47 del banco externo B sobre copia temporal, sin NumAlg.

## Hilbert pareado — nueve estados NumAlg

`reference/B_paired/hilbert_input.json` sella los datos binary64 derivados de la construcción histórica SciPy Hilbert y RHS `A@ones`. No se regenera el RHS en macOS. `numalg_hilbert` ejecuta LU propia y resolución inicial, refinamiento con presupuesto 1 y presupuesto 8. `reference/compare_hilbert.py` calcula solución racional exacta de los datos almacenados, eta y berr racionales; valida que ambos diagnósticos publicados coincidan bit a bit en los nueve estados y eta no aumente. El contraste opcional SciPy usa LU y correcciones con los mismos datos y mismo criterio de confirmación, no es dependiente operacional. Referencias históricas MP-F1-B usaban otro recorrido del solucionador y no deben mezclarse con esta comparación.

| n | Error relativo ∞ inicial NumAlg | Presupuesto 1 | Presupuesto 8 | Correcciones aceptadas |
|---:|---:|---:|---:|---:|
| 3 | 1.6653345369377429e-15 | 5.551115123125058e-17 | 5.551115123125058e-17 | 1 |
| 6 | 7.054135054071197e-11 | 7.054135054071197e-11 | 7.054135054071197e-11 | 0 |
| 10 | 5.532940700829985e-05 | 2.0177020612866466e-09 | 7.369330432451891e-14 | 2 |

En n=10, eta final NumAlg 9.475279593574099e-19 frente a SciPy 3.1585542542943915e-18; error hacia adelante SciPy 1.7948505411711505e-16 frente a 7.369330432451891e-14 de NumAlg. NumAlg logró menor eta, no menor error hacia adelante. n=6 no acepta corrección por el contrato estricto; SciPy acepta una y alcanza 1.1101700759820698e-16. Ninguna estrategia se declara universalmente superior. La elección de eta como único gate es una cuestión experimental futura; no debe cambiarse para obtener retrospectivamente una mejora. `hilbert_native.csv` y `hilbert_comparison.csv` preservan todas las salidas, incluidos estancamientos y advertencias.

## Rendimiento y memoria

El banco B mide 5 calentamientos +20 repeticiones, mediana y p95 por escenario. `benchmark_B_full.csv` contiene 46 filas: núcleo factor/solve/QR alto/ancho/LS n=8,32,128,256 y p=1/8 donde aplica; diagnósticos completos y refine sólo n=8,32 para controlar coste. Es una ejecución del mismo núcleo aritmético antes de la incorporación de validaciones de punteros requeridos y del formateo de fuente; se conserva `benchmark_B_full_provenance.json` con huellas del binario y biblioteca medidos. La versión final se volvió a medir en 8 y 32 (`benchmark_B_final_8_32.csv`, 26 filas). No se atribuyen los tiempos 128/256 a una medición exacta de la revisión final; repetir la cuadrícula completa en macOS. Los comparadores de A se vuelven a ejecutar en la biblioteca final (`benchmark_A_regresion.csv`). El benchmark de B no compara tiempos con SciPy, no permite inferir superioridad en rendimiento. Todas las filas del banco comprobaron invariantes/errores según la tolerancia definida. El workspace real/índices son capacidades anunciadas/realmente reservadas por el banco; `used_doubles` y `used_indices` son ledger del layout. Pila individual compilador: quality 2984 B, ratio_round 1704 B, tri 1384 B en la configuración registrada (no máximo simultáneo ni RSS). La reducción del workspace conservador, coste de QR y estimador de condición serán líneas de optimización; no modificar contrato sin evidencia.

## Gates y pendientes

G0: revisiones, integridad, A-HF1 y fuentes rectoras recuperadas; pendientes fundacionales explícitos. G1: 15 funciones B implementadas; G2: 45 aplicables y bancos adicionales PASS; G3: 36 originales y controles ampliados PASS; G4: 1294 regresión A PASS; G5: Hilbert pareado PASS en criterio y diagnósticos, resultados comparativos conservados; G6: Linux sanitizadores e instalación PASS; G7: macOS y R–C23 pendientes; G8: línea base de rendimiento y memoria Linux obtenida con alcance indicado; faltan perfil diagnóstico 128/256 y repetición final completa. No se ha publicado repositorio, fijado ABI estable, ni implementado C, ni se garantiza precisión general en todas las entradas extremas. El orden de múltiples errores simultáneos no está exhaustivamente probado. Cierre de B requiere ratificación y reproducción local. No modificar motores consumidores automáticamente.
