# Contratos operacionales MP-F2-B (0.2.0-dev)

Autor del proyecto: Rubén Alexander More Valencia. Fuentes rectoras: MP-F1-Final D01 y D04, NA-F1-B, encabezados consolidados. Este documento describe el comportamiento implementado; las precisiones nuevas son decisiones de esta candidatura, no cambios silenciosos del histórico.

## API y formas

| Símbolo `vmar_nab_*` | Entrada principal | Salida / propiedad |
|---|---|---|
| `workspace_required` | m,n,p positivos | D doubles e I size_t, ambas salidas atómicas |
| `tri_solve` | T n×n, B n×p, triángulo, unidad 0/1, transposición | X n×p, resuelve T u op(T) |
| `lu` | A n×n | LU compacto n×n y permutación final de filas |
| `lu_solve` | LU, perm, B n×p | X n×p, reutiliza factores |
| `qrcp` | A m×n, k=min(m,n) | QR compacto m×n, tau k, perm n |
| `qr_form_q` | QR compacto, tau k | Q económica m×k, Q=H0…H(k−1) |
| `qr_rank` | QR compacto, política atol/rtol | rango prefijo, umbral reportado |
| `cholesky` | A simétrica n×n | L inferior n×n, arriba ceros |
| `cholesky_solve` | L inferior, B n×p | X n×p, resuelve L y Lᵀ |
| `lstsq` | QR m×n, m≥n rango completo, tau, perm, B m×p | X n×p, no ecuaciones normales |
| `project` | QR m×n, m≥n rango completo, tau, B m×p | Y m×p, Q Qᵀ B |
| `lu_logdet` | LU no singular, perm | signo ±1 y logabs finito |
| `lu_rcond_inf` | A, LU, perm | estimación escalar recíproca en [0,1] |
| `solution_quality` | A m×n, x n, b m | eta_inf y berr, disponibilidad 3 |
| `lu_refine` | A, LU, perm, b, inicial, configuración | x confirmado, calidad, iteraciones aceptadas |

Las firmas C23 están en `include/vmar_numalg/{workspace,linear,factorization,diagnostics,types,status}.h`. `numalg.h` incorpora A y B. C permanece reservado: no se declaran ni exportan las nueve funciones espectrales. LU: A[perm,:]=L U. QRCP: A[:,perm]=Q R; `tau` se conserva en [0,2], colas nulas `tau=0`. Permutaciones son biyecciones finales con índices base cero, no secuencias de swaps. Los empates de magnitudes exactas usan primer índice disponible. Factor externo: el llamador garantiza consistencia matemática con A y con la política; NumAlg comprueba formas, finitud activa, permutaciones, tau y pivotes pertinentes; no reconstruye el factor en cada solve.

## Memoria, representación y atomicidad

Se mantiene la convención A-HF1: binary64 nearest-even, subnormales, sin FTZ/DAZ, vistas de strides positivos y capacidad expresada en elementos, no colisiones entre índices lógicos, cálculo checked de bytes e intervalos. El llamador garantiza punteros válidos, alineamiento, lifetime y capacidad real. Salidas (incluidos perm, tau y quality) disjuntas entre sí y de las entradas y workspace; real e índices disjuntos entre sí. Workspace puede alterarse ante error. Inputs pueden compartir memoria; padding de salidas no se escribe. No asignación dinámica implícita ni VLA en la biblioteca. El orden de varias invalidaciones simultáneas no ha sido auditado exhaustivamente; la matriz de pruebas utiliza fallos aislados. Se validan punteros requeridos explícitamente antes de vistas.

Triangular y Cholesky solve no leen el triángulo inactivo, y tri con diagonal unitaria ignora sus bits. Cholesky exige simetría exacta, incluyendo igualdad ±0, y rechaza radicando no positivo; no certifica indefinición algebraica exacta. Un pivote cero operacional no prueba singularidad algebraica exacta. Para QR y LS, la política numérica no certifica rango algebraico. Los mínimos cuadrados deficientes en rango y wide de norma mínima pertenecen a C.

## Workspace contractual B

D=8mn+8np+8mp+16(m+n+p)+64; I=4(m+n+p)+16. Todo producto, suma y tamaño bytes se comprueba. Usar p=1 para factorizaciones, Q, condición, determinante, quality y refine; p=columnas RHS para solve/LS/project. La consulta de rango no usa workspace. Se requiere la cota completa aunque una operación utilice menos memoria. Ledger exacto de segmentos externos (contiguos, índices independientes):

| Operación | Segmentos real (doubles) | Índices |
|---|---:|---:|
| tri, lu_solve, chol_solve | n p | 0 |
| lu | n² | n |
| cholesky | n² | 0 |
| qrcp | mn + k + m | n |
| qr_form_q | mk | 0 |
| lstsq | mp + np | 0 |
| project | mp | 0 |
| logdet, quality | 0 | 0 |
| rcond_inf | 3n (columna, mantisas, exponentes) | 0 |
| refine | 4n (confirmada, residuo, corrección, candidato; después 3n reutilizados para condición) | 0 |

Todos estos usos son ≤D e I para formas válidas positivas. El scratch entero está en pila y no forma parte del workspace. `linear_workspace` prueba 13 operaciones con asignación real de cota exacta y ambos casos uno menos, verificando salidas intactas. Sanitizadores no prueban todos los tamaños posibles; ledger, aritmética checked y banco dimensional complementan la evidencia. Los registros `used_doubles` son conteos derivados del layout, no medición instrumental del máximo RSS.

## Aritmética y perfiles

A se mantiene byte por byte en sus fuentes C23. B reutiliza `na_product`, `na_round`, `na_sqrt` del acumulador existente. Para preservar A sin refactorización, `linear_internal.h` contiene los helpers privados derivados de A-HF1 como `static inline`; no se añaden símbolos públicos. Mantener sincronizados los helpers en futura consolidación interna.

* LU: pivoteo parcial determinista; cociente ordinario de pivotes (magnitud ≤1 para factores válidos). Actualización Schur explícita C23 `fma(-l,u,a)` como primitiva de un solo redondeo, con ruta exacta de A cuando resultado cero para preservar el signo de underflow. Sin BLAS/LAPACK, sin fast-math, sin contracción implícita. Esto no garantiza factores completos correctamente redondeados.
* Triangular y Cholesky: numeradores exactos de forma `b−Σ a*x`. La nueva división de magnitudes enteras del acumulador implementa cociente RN-even, incluyendo normal/subnormal/overflow. En Cholesky el radicando exacto se evalúa con factores redondeados; raíz propia de A. La división entera no requiere que el numerador intermedio sea un double representable.
* QR Householder con pivoteo: recalcular las normas de cola cuadráticas exactas y comparar sus magnitudes; aplicar reflectores de forma compacta. Construir tau/colas con norma en mantisa-exponente para evitar denominador fuera de rango; alpha desde raíz correctamente redondeada. Las actualizaciones de reflectores tienen una ruta escalada para productos internos fuera de rango o subnormales. QR es perfil estable, no bit-exact; para fronteras extremas no generales se admite estado de rango explícito, no promesa de precisión relativa sobre toda matriz. La conservación de ambos valores de una diagonal extrema se prueba; el gate espectral de C no se declara ejecutado.
* Rank QR: max(|r_ii|); tau=max(atol,rtol*max) con comparación exacta de productos diádicos antes del redondeo; umbral reportado RN64, rango prefijo estricto. No inferir rango exacto de este cálculo.
* Logdet: paridad de la permutación final y signos de U; suma exacta de los logaritmos ya redondeados por libm. Los dos casos D05a/b singulares son contextuales; API devuelve ERR_ZERO_PIVOT para factor singular.
* Rcond: resolver e_j y acumular norma infinito por filas sin almacenar inversa; reescalamiento de RHS por potencias de dos si ocurre rango intermedio (retorno al exponente original). Es una estimación; los casos extremos pueden producir rcond=0 por redondeo o error numérico explícito, no un certificado de singularidad.

## Diagnósticos y refinamiento

Residuo exacto `r_i=b_i−Σ a_ij*x_j`, no `b−RN(Ax)`. Error hacia atrás eta = max|r_i| / (max fila Σ|a_ij|*max|x_j| + max|b_i|), berr = max_i |r_i| / (Σ|a_ij*x_j|+|b_i|). Numeradores/denominadores se construyen en acumulador exacto; el producto de norma de fila por norma de x se acumula directamente como suma de productos. El cociente de magnitudes utiliza normalización entera, división binaria, comparación de resto y desempate al par. Convención 0/0=0. 207 casos independientes con Fraction contrastan bits; 195 casos triangulares contrastan división y expresiones intermedias extremas. No se redondea r a double antes de diagnosticar. FF03 devuelve eta=berr=1 aunque r redondee a −0.

Refine: evalúa solución inicial, usa factores existentes para resolver corrección con residuo redondeado una sola vez, calcula candidato RN(x+delta), confirma sólo si eta publicada disminuye estrictamente. `iterations` cuenta correcciones aceptadas, no intentos. `max_iterations=0` válido. Si no mejora, conservar confirmada y `WARN_STAGNATION`; si agotado presupuesto y eta>objetivo, `WARN_BUDGET`; si corrección fuera de rango, conservar mejor y `WARN_CORRECTION_RANGE`. Rcond calculado cuando disponible; error recuperable de rango/diagnóstico numérico deja el bit apagado. `WARN_ILL_CONDITIONED` si rcond ≤max(n*u,rcond_warn), `WARN_RCOND_ROUNDED_ZERO` separado. Estado OK no certifica condición favorable ni menor error hacia adelante. No se altera automáticamente el criterio de aceptación, ni se regulariza en B. El consumidor puede fijar eta_target y rcond_warn.
