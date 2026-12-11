# 1.3.0 — NA-H01–04 · 2026-12-11

Ampliación algebraica para sistemas dinámicos, control y estimación. Ocho operaciones matriciales y tres símbolos públicos nuevos, con consumidores R y Python. Incluye Schur real, exponencial matricial, Sylvester y Lyapunov continuas y discretas, CARE y DARE. NA-H05 sigue condicionado a sus consumidores.

Validación macOS: 18/18 pruebas CTest Release, 18/18 ASan/UBSan, 73/73 pruebas Python, `R CMD check: Status: OK`, ocho operaciones NA-H contrastadas en R y 186 comparaciones numéricas con 12 rechazos esperados. Se conservaron los 52 símbolos anteriores y se verificaron 55/55 símbolos. Los 230 valores del contrato FFI histórico y los 79 valores de composición coincidieron bit a bit. Los bancos de rendimiento locales se omitieron por configuración. Véase [recibo macOS](evidence/NA_H/acceptance_macos.md) y [reporte NA-H](docs/NA_H/Informe_1_3.md).

# 1.2.0 — NA-AD-01

- MF01–MF06: direct native structured GEMM/add/sub/conjugate/scalar division, dual elemental rules, grouped tangents, differentiated LU solve, unpivoted QR, resource query.
- 47 original symbols retained, 5 new symbols; FFI v1 unchanged. Native math reuses the exact accumulator and Householder/LU implementations. Explicit block paths retained for comparisons.
- Linux 17/17 Release and ASan/UBSan, 68 Python tests, 528 independent new contrasts, 1084 spectral contrasts; historical FFI and Hilbert CSV unchanged. Structured 302/304 (known exceptions retained). macOS and R reproduction subsequently passed on 8 December 2026 (author-provided logs): 17/17 Release and sanitizer suites, 68/68 Python tests, 528/528 new contrasts, R CMD check Status: OK; 230 R–FFI and 79 composition values matched bitwise. macOS solve n=128/p=4: 3.89×. Colab remains unexecuted.
- Installed comparison: up to 3.50× solve speedup in tested n=128/p=4 case; n=8 slower. 73.18% lower accounted FFI buffers in the n=128 solve, same 256 MiB ceiling. No general AD tape, reverse-mode, GPU or stiff solver.

# 1.1.0 — NA-CX-01

- Nuevos contextos algebraicos complex, dual y split en los consumidores R/Python, reutilizando el núcleo real y FFI v1.
- Coordenadas polares escalares complejas; operaciones matriciales estructuradas, resolución, rango, pseudoinversa, mínimos cuadrados, Tikhonov y valores propios hermíticos bajo sus contratos.
- Preservados los 47 símbolos y los archivos matemáticos C23 de 1.0.0. Metadatos de distribución 1.1.0.
- Banco 302/304 en Linux y macOS (dos solicitudes no convergentes de deficient9). No se declara soporte espectral general.
- Candidatura macOS: 16/16 Release y sanitizadores, 60/60 Python, R CMD check Status: OK.
- MP-RG-003: reutilización algebraica contextual. Ver docs/RESULTADOS_1_1_0.md.

# 1.0.0 — MP-F2-Final

- Primera distribución de publicación: 44 operaciones matemáticas C23, tres símbolos FFI v1 y consumidores R/Python 1.0.0.
- OPT-A: producto temporal disperso de hasta cinco bloques, sin reducir la capacidad del acumulador permanente ni cambiar los contratos. OPT-B descartado por desempeño inferior en GEMM.
- 16 suites CTest por configuración Release, ASan/UBSan y mantisa binary64; 262144 transiciones, 4096 redondeos y 2521 raíces comparadas con D-HF2. 1084 contrastes espectrales; 52 pruebas del consumidor Python instalado.
- Aceleración medida hasta 5.09× frente a D-HF2; se registran también casos sin mejora. Evidencia en `evidence/Final_linux`.
- HF1 y HF2 R preservados. D-HF2 obtuvo `R CMD check: Status: OK` en macOS; R/macOS 1.0.0 aún pendiente de reproducción.
- Documentación bilingüe, catálogo completo, ejemplos C23/R/Python, cuaderno Colab y procedimiento de publicación. Mejoras posteriores por versionado (MP-RG-002).

---

## Historial de desarrollo (estados al momento de cada entrega)

# MP-F2-D — 0.4.0-dev

- FFI v1 candidata (3 símbolos), preserva los 44 de A–B–C.
- Python wheel y paquete R fuente; 52 casos directos C23–FFI, 40 contratos.
- Composiciones con fuentes selladas EQUDIF y vMAR; R y macOS D pendientes.

# 0.2.0-dev — MP-F2-B candidato
- Preserva las 20 funciones A-HF1 y los núcleos `numalg.c`, `exact.c`.
- 15 funciones B: LU parcial, QRCP Householder, Cholesky, tri, solve, LS, project, logdet, rcond, quality y refine.
- División binaria exacta de magnitudes para numeradores triangulares y diagnósticos; FMA explícita como primitiva single-round para actualizaciones; escalamiento seguro de reflectores/condición.
- 658 comprobaciones B y 1294 regresión A; pruebas de workspace, consumidores instalados, Hilbert pareado, benchmark y logs visibles.
- Validación Linux; macOS y R–C23 pendientes. C, FFI estable, publicación y optimización se conservan para fases posteriores.

# 0.1.0-dev — MP-F2-A / HF1
- Primera implementación nativa C23 de 20 operaciones, acumulador diádico, redondeo y raíz exacta, vistas y staging.
- HF1: nombre privado `finite` reemplazado por `na_view_is_finite` para AppleClang, validado por el investigador en macOS y RStudio.

## 0.3.0-dev — MP-F2-C
- Nine spectral operations and 44 public operational symbols; original A-HF1/B mathematical sources preserved.
- Symmetric cyclic Jacobi and one-sided Jacobi SVD, separate exponent representation, exact rank comparison, spectral solves, projectors, bases, Tikhonov.
- 304 additional C native checks; 1,084 external comparisons; full A/B regression, ASan/UBSan and installed consumers in Linux. Forced binary64 mantissa profile verified.
- macOS and R-C23 C reproduction, larger benchmarks, public FFI and publication remain pending.
