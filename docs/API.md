# Catálogo de operaciones vMAR.NumAlg 1.3.0

El catálogo conserva las 44 operaciones históricas. NA-AD-01 añade diez identificadores y NA-H01–04 incorpora ocho operaciones nuevas. Cada conjunto mantiene su propio contrato.

**Extensión NA-AD-01:** [contratos de funciones elementales, tangentes, QR y memoria](DIFERENCIAL_1_2.md).

Las 44 operaciones matemáticas se exponen mediante la API C23 y el protocolo FFI v1. El catálogo identifica las mismas operaciones en Python y R. Las consultas de workspace forman parte del catálogo; `solve` / `na_solve` es una composición adicional de conveniencia (LU + solve), no una nueva operación FFI.

## Operaciones NA-H01–04 (1.3.0)

La ampliación añade Schur real, exponencial matricial, Sylvester y Lyapunov continuas y discretas, CARE y DARE. Son ocho operaciones disponibles en el consumidor Python y en `na_dinamica()` para R. La API nativa C23 y la memoria de trabajo se definen en [dynamics.h](../include/vmar_numalg/dynamics.h). Consulte el [contrato, ecuaciones, errores y evidencia](NA_H/Informe_1_3.md).

| Familia | Python | R |
|---|---|---|
| Schur real | `schur(A)` | `na_dinamica(motor, "schur", A)` |
| Exponencial | `expm(A)` | `na_dinamica(motor, "expm", A)` |
| Sylvester | `sylvester(A, B, C, discrete=...)` | `sylc` / `syld` |
| Lyapunov | `lyapunov(A, C, discrete=...)` | `lyapc` / `lyapd` |
| Riccati | `care(A,B,Q,R)` / `dare(A,B,Q,R)` | `care` / `dare` |

CARE y DARE devuelven X, K y diagnósticos bajo la convención de control `u = -Kx`. NA-H agrega tres símbolos nativos y conserva los 52 símbolos públicos de la versión 1.2.0. La validación macOS consta en [el recibo 1.3.0](../evidence/NA_H/acceptance_macos.md).

**Ejemplos ejecutables completos:** [Python](../examples/python/todas_las_operaciones.py), [R](../examples/R/todas_las_operaciones.R), [C23](../examples/quickstart.c). Los valores esperados a continuación corresponden a los datos de los ejemplos. Los factores ortogonales pueden cambiar de signo sin cambiar el subespacio. Las cifras con raíces o fracciones admiten las tolerancias contractuales. Véase [FFI_OPERATIONS.csv](FFI_OPERATIONS.csv) para los identificadores y tamaños de transporte.

## Datos de ejemplo

```python
from vmar_numalg import NumAlg
na = NumAlg()
x, y = [3,-4], [1,2]
A = [[1,2,3],[4,5,6]]
B = [[1,2],[0,1],[-1,0]]
T = [[2,0],[1,3]]
P = [[0,2],[1,3]]
D = [[1,0],[1,1],[1,2]]
S = [[4,2],[2,3]]
H = [[4,1],[1,3]]
J = [[1,1,0],[0,0,2]]
F, G, L = na.lu(P), na.qrcp(D), na.cholesky(S)
K, V = na.lu(H), na.svd(J)
U = na.svd([[1,0,0],[0,.01,0],[0,0,.0001]])
```

En R, crear `motor <- na_abrir()` y las mismas matrices por filas, como se muestra en el script completo; `mat` es la función auxiliar de ese ejemplo. Todas las operaciones R de las tablas reciben `motor` como primer argumento.

## A — Aritmética y álgebra (20)

| ID / símbolo C23 | Operación y ejemplo Python | Ejemplo R | Resultado o propiedad |
|---|---|---|---|
| 01 · `vmar_na_workspace_required` | Capacidad real necesaria para una salida A. `na.workspace_required(2, 3)` | `na_workspace_required(motor, 2, 3)` | 6 doubles. |
| 02 · `vmar_na_dot` | Producto interno, acumulación exacta. `na.dot([1e16, 1, -1e16], [1, 1, 1])` | `na_dot(motor, c(1e16, 1, -1e16), rep(1, 3))` | 1. |
| 03 · `vmar_na_norm_l1` | Suma de magnitudes. `na.norm_l1(x)` | `na_norm_l1(motor, x)` | 7. |
| 04 · `vmar_na_norm_l2` | Norma euclidiana. `na.norm_l2(x)` | `na_norm_l2(motor, x)` | 5. |
| 05 · `vmar_na_norm_linf` | Máxima magnitud. `na.norm_linf(x)` | `na_norm_linf(motor, x)` | 4. |
| 06 · `vmar_na_distance_l2` | Distancia euclidiana. `na.distance_l2([1, 2], [4, 6])` | `na_distance_l2(motor, c(1, 2), c(4, 6))` | 5. |
| 07 · `vmar_na_copy_vec` | Copia de vector. `na.copy_vec(x)` | `na_copy_vec(motor, x)` | (3, -4). |
| 08 · `vmar_na_scale_vec` | Multiplicación por escalar. `na.scale_vec(2, x)` | `na_scale_vec(motor, 2, x)` | (6, -8). |
| 09 · `vmar_na_add_vec` | Suma de vectores. `na.add_vec(x, y)` | `na_add_vec(motor, x, y)` | (4, -2). |
| 10 · `vmar_na_sub_vec` | Diferencia de vectores. `na.sub_vec(x, y)` | `na_sub_vec(motor, x, y)` | (2, -6). |
| 11 · `vmar_na_axpy` | Composición alpha*x+y. `na.axpy(2, x, y)` | `na_axpy(motor, 2, x, y)` | (7, -6). |
| 12 · `vmar_na_norm_frobenius` | Norma matricial de Frobenius. `na.norm_frobenius(A)` | `na_norm_frobenius(motor, A)` | sqrt(91). |
| 13 · `vmar_na_copy_mat` | Copia de matriz. `na.copy_mat(A)` | `na_copy_mat(motor, A)` | A. |
| 14 · `vmar_na_transpose` | Transposición. `na.transpose(A)` | `na_transpose(motor, A)` | A transpuesta (3×2). |
| 15 · `vmar_na_scale_mat` | Escalamiento matricial. `na.scale_mat(2, A)` | `na_scale_mat(motor, 2, A)` | 2A. |
| 16 · `vmar_na_add_mat` | Suma matricial. `na.add_mat(A, A)` | `na_add_mat(motor, A, A)` | 2A. |
| 17 · `vmar_na_sub_mat` | Resta matricial. `na.sub_mat(A, A)` | `na_sub_mat(motor, A, A)` | Matriz 2×3 de ceros. |
| 18 · `vmar_na_outer` | Producto exterior. `na.outer([1, 2], [3, 4, 5])` | `na_outer(motor, c(1, 2), c(3, 4, 5))` | Filas (3,4,5), (6,8,10). |
| 19 · `vmar_na_gemv` | Producto matriz-vector. `na.gemv(A, [2, 0, -1])` | `na_gemv(motor, A, c(2, 0, -1))` | (-1, 2). |
| 20 · `vmar_na_gemm` | Producto de matrices. `na.gemm(A, B)` | `na_gemm(motor, A, B)` | Filas (-2,4), (-2,13). |
## B — Resolución y factorizaciones (15)

| ID / símbolo C23 | Operación y ejemplo Python | Ejemplo R | Resultado o propiedad |
|---|---|---|---|
| 21 · `vmar_nab_workspace_required` | Consulta workspace B, reales e índices. `na.linear_workspace_required(2, 3, 2)` | `na_linear_workspace_required(motor, 2, 3, 2)` | (304,44). |
| 22 · `vmar_nab_tri_solve` | Sustitución triangular inferior. `na.tri_solve(T, [4, 8])` | `na_tri_solve(motor, T, c(4, 8))` | Columna (2,2). |
| 23 · `vmar_nab_lu` | LU compacta con pivoteo. `na.lu(P)` | `na_lu(motor, P)` | Permutación Python [1,0]; R c(2,1). |
| 24 · `vmar_nab_lu_solve` | Resuelve con factores LU reutilizados. `na.lu_solve(F, [4, 7])` | `na_lu_solve(motor, F, c(4, 7))` | Columna (1,2). |
| 25 · `vmar_nab_qrcp` | QR Householder con pivoteo de columnas. `na.qrcp(D)` | `na_qrcp(motor, D)` | QR compacta, tau y perm. |
| 26 · `vmar_nab_qr_form_q` | Reconstruye Q económica. `na.qr_form_q(G)` | `na_qr_form_q(motor, G)` | Q de 3×2 con columnas ortonormales. |
| 27 · `vmar_nab_qr_rank` | Rango operacional QR. `na.qr_rank(G)` | `na_qr_rank(motor, G)` | Rango 2. |
| 28 · `vmar_nab_cholesky` | Factor inferior de matriz simétrica definida positiva. `na.cholesky(S)` | `na_cholesky(motor, S)` | L tal que LL^T=S. |
| 29 · `vmar_nab_cholesky_solve` | Resuelve con Cholesky. `na.cholesky_solve(L, [8, 8])` | `na_cholesky_solve(motor, L, c(8, 8))` | Columna (1,2). |
| 30 · `vmar_nab_lstsq` | Mínimos cuadrados QR de rango columna completo. `na.qr_lstsq(G, [1, 2, 2])` | `na_qr_lstsq(motor, G, c(1, 2, 2))` | Columna (7/6, 1/2). |
| 31 · `vmar_nab_project` | Proyección ortogonal mediante QR. `na.qr_project(G, [1, 2, 2])` | `na_qr_project(motor, G, c(1, 2, 2))` | Columna (7/6, 5/3, 13/6). |
| 32 · `vmar_nab_lu_logdet` | Signo y logaritmo del valor absoluto del determinante. `na.lu_logdet(F)` | `na_lu_logdet(motor, F)` | sign=-1, logabs=log(2). |
| 33 · `vmar_nab_lu_rcond_inf` | Estimación de condición recíproca en norma infinito. `na.lu_rcond_inf(P, F)` | `na_lu_rcond_inf(motor, P, F)` | Positivo, no superior a 1 (aprox.). |
| 34 · `vmar_nab_solution_quality` | Errores hacia atrás normwise y componentwise. `na.solution_quality(P, [1, 2], [4, 7])` | `na_solution_quality(motor, P, c(1, 2), c(4, 7))` | eta_inf=0, berr=0; consultar máscara. |
| 35 · `vmar_nab_lu_refine` | Refinamiento con correcciones confirmadas. `na.lu_refine(H, K, [6, 7], [0, 0])` | `na_lu_refine(motor, H, K, c(6, 7), c(0, 0))` | x=(1,2), eta_inf=0. |
## C — Álgebra espectral (9)

| ID / símbolo C23 | Operación y ejemplo Python | Ejemplo R | Resultado o propiedad |
|---|---|---|---|
| 36 · `vmar_nac_workspace_required` | Consulta workspace C, reales e índices. `na.spectral_workspace_required(2, 3, 2)` | `na_spectral_workspace_required(motor, 2, 3, 2)` | (1040,88). |
| 37 · `vmar_nac_eigh` | Autovalores y autovectores reales simétricos. `na.eigh([[4, 3], [3, 10]])` | `na_eigh(motor, mat(c(4, 3, 3, 10), 2, 2))` | Autovalores 7 ± 3 sqrt(2), ascendentes. |
| 38 · `vmar_nac_svd` | SVD económica, valores descendentes. `na.svd(J)` | `na_svd(motor, J)` | sigma=(2,sqrt(2)), U 2×2, Vt 2×3. |
| 39 · `vmar_nac_rank` | Rango según umbral absoluto/relativo. `na.rank([1, 1e-8, 1e-12], atol=1e-10, rtol=0)` | `na_rank(motor, c(1, 1e-8, 1e-12), atol=1e-10, rtol=0)` | Rango 2. |
| 40 · `vmar_nac_pinv` | Pseudoinversa del modelo retenido. `na.pinv(V)` | `na_pinv(motor, V)` | Matriz 3×2, J J+ J ≈ J. |
| 41 · `vmar_nac_lstsq` | Solución de norma mínima por SVD. `na.lstsq(V, [2, 4])` | `na_lstsq(motor, V, c(2, 4))` | Columna (1,1,2). |
| 42 · `vmar_nac_project` | Proyecta en uno de cuatro espacios fundamentales. `na.project(V, [1, -1, 0], space="right_null")` | `na_project(motor, V, c(1, -1, 0), espacio="right_null")` | Columna (1,-1,0). |
| 43 · `vmar_nac_basis` | Base completa con columnas activas primero. `na.basis(V, space="right_null")` | `na_basis(motor, V, espacio="right_null")` | 3×3, una dirección activa y dos columnas cero. |
| 44 · `vmar_nac_tikhonov` | Resuelve problema regularizado con lambda positiva. `na.tikhonov(U, [1, 0.01, 0.0011], 0.001)` | `na_tikhonov(motor, U, c(1, 0.01, 0.0011), 0.001)` | Columna aprox. (0.999999,0.990099,0.108911). |

## Elección de método

| Problema | Operación recomendada dentro del alcance de NumAlg |
|---|---|
| Matriz cuadrada no singular | LU + `lu_solve`; `solve` compone ambas. |
| Matriz simétrica definida positiva | Cholesky + `cholesky_solve`; no se simetriza automáticamente. |
| Mínimos cuadrados con rango columna completo | QRCP + `qr_lstsq`; no forma ecuaciones normales. |
| Matriz rectangular o deficiente en rango | SVD + `lstsq` / `pinv`, con política de rango explícita. |
| Observaciones perturbadas, problema inverso | SVD + `tikhonov`, lambda positiva elegida por el investigador. |
| Sensibilidad de una solución | `solution_quality`, `lu_rcond_inf`, `lu_refine`; interpretar conjuntamente. |
| Direcciones principales de matriz simétrica | `eigh`; no sustituye un eigensolver general. |

## Contratos de factores, rango y diagnóstico

- `lu` retorna `lu` compacto y `perm`; `qrcp` retorna `qr`, `tau`, `perm`. No usar factores pertenecientes a otra matriz. En C/Python, permutaciones de base 0; en R de alto nivel, base 1. El protocolo plano siempre es base 0.
- `eigh`: `values`, `q`, `quality`. `svd`: `u`, `sigma`, `vt`, `quality`; `k=min(m,n)` y dimensiones U=m×k, Vt=k×n. Valores propios ascendentes, valores singulares descendentes.
- Umbral espectral `max(atol, rtol*sigma_max)`: retiene valores estrictamente mayores. La comparación interna conserva el umbral diádico antes de redondear. El rango de QR es operacional sobre el prefijo diagonal, no una certificación espectral. Por defecto los consumidores utilizan `atol=0`, `rtol=1e-14`; justificar o cambiar esos valores según el problema. Eigh/SVD: `rotation_rtol=8*2^-53`, `max_sweeps=100` por defecto.
- `basis` y `project` admiten `column`, `row`, `left_null`, `right_null`. Las bases devuelven una matriz ambiente cuadrada; las columnas activas van primero y las inactivas son cero. Si se trunca el rango, los cuatro espacios corresponden al modelo retenido. Los proyectores son aplicados a las columnas de B.
- Los métodos de resolución devuelven matriz aun si B es un vector. `gemv` devuelve un vector; `lu_refine` devuelve `x` vector y `quality`. Los diagnósticos lineales contienen `eta_inf`, `berr`, `rcond_inf`, `available`, `warnings`, `iterations`; los espectrales, `sweeps`, `reconstruction`, `orthogonality_left`, `orthogonality_right`, `residual_left`, `residual_right`, `available`, `warnings`.

### Máscaras de disponibilidad

| Bit | Campo disponible |
|---:|---|
| 1 | eta_inf |
| 2 | berr |
| 4 | rcond_inf |
| 8 | reconstruction |
| 16 | orthogonality_left |
| 32 | orthogonality_right |
| 64 | residual_left |
| 128 | residual_right |

En Python: `bool(quality["available"] & 4)` indica disponibilidad de rcond. En R: `bitwAnd(as.integer(quality$available), 4L) != 0L`. Un campo no disponible se inicializa a +0, pero no es una medición cero. Advertencias: bits 1 mal condicionamiento, 2 estancamiento, 4 presupuesto, 8 corrección fuera de rango, 16 rcond redondeada a cero. Refinamiento acepta mejora estricta del eta publicado; no garantiza mejora hacia adelante. Ver [`diagnostics.h`](../include/vmar_numalg/diagnostics.h).

## Manejo de errores

Los estados 0–14 pertenecen a la API nativa; 15 y 16 son propios de la FFI (asignación y límite de recursos). En Python los errores nativos se exponen mediante `NumAlgError.code`; en R mediante la condición `vmar_numalg_error` con campo `codigo`. Las envolturas pueden detectar formas inválidas antes de ejecutar el motor. No se reemplazan fallos por resultados parciales ni por soluciones de otro motor.

```python
from vmar_numalg import NumAlgError
try:
    na.lu([[1,2],[2,4]])
except NumAlgError as err:
    print(err.code)  # 9: pivote calculado cero
```

```r
tryCatch(na_lu(motor, matrix(c(1,2,2,4), 2, byrow=TRUE)),
         vmar_numalg_error = function(e) print(e$codigo))
```

En C23 los estados se comprueban antes de leer resultados. El llamador suministra vistas válidas, capacidades y workspace disjunto; las salidas confirmadas no se alteran ante error. El adaptador FFI administra memoria con un límite explícito. Consultar [contratos A](CONTRATOS_A.md), [B](CONTRATOS_B.md), [C](CONTRATOS_C.md), [FFI](FFI_V1.md) y las cabeceras de `include/vmar_numalg/` para las firmas completas.

## Ampliación NA-CX-01 (1.1.0)

Las 44 operaciones anteriores y FFI v1 permanecen intactas. Python: `ctx=na.structured("complex")`; R: `ctx<-na_estructurada(motor,"complex")`. Dominios disponibles: `complex`, `dual`, `split`. Los métodos del contexto se describen en [ESTRUCTURAS_1_1.md](ESTRUCTURAS_1_1.md).

| Métodos | Responsabilidad | Dominio |
|---|---|---|
| `pair`, `embed`, `stack` | Componentes, bloques, apilamiento | Todos |
| `add`, `sub`, `conjugate`, `gemm`, `solve` | Aritmética y resolución invertible | Todos |
| `cartesian`, `as_complex` | Entrada/recuperación compleja (`as_complex` pertenece al par Python) | Complejo |
| `dot`, `adjoint`, `norm` | Producto hermítico, adjunto y Frobenius | Complejo |
| `from_polar`, `to_polar` | Coordenadas polares escalares, radianes | Complejo |
| `rank`, `pinv`, `lstsq`, `tikhonov` | Composición con SVD real, condicionada a convergencia | Complejo |
| `eigh_values` | Valores propios hermíticos por parejas | Complejo |

Ejemplos: [Python](../examples/python/estructuras.py), [R](../examples/R/estructuras.R), [C23 directo](../examples/structured.c). El ejemplo C23 histórico utiliza bloques explícitos; en 1.1.0 no se añadieron símbolos C. En 1.2.0 existen cinco símbolos adicionales y diez identificadores NA-AD-01; véase [contrato diferencial](DIFERENCIAL_1_2.md).

## Acceso a la extensión 1.2.0

| Operación NA-AD-01 | Python | R |
|---|---|---|
| Funciones elementales unarias | `ad.unary(...)` | `ad$unary(...)` |
| Funciones binarias | `ad.binary(...)` | `ad$binary(...)` |
| GEMM con tangentes | `ad.gemm(...)` | `ad$gemm(...)` |
| Resolución dual con LU reutilizada | `ad.solve(...)` | `ad$solve(...)` |
| QR sin pivoteo | `ad.qr(..., diagnostics=True)` | `ad$qr(..., diagnostics=TRUE)` |
| Consulta anticipada de recursos | `ad.layout(...)` | `ad$layout(...)` |

Crear `ad=na.differential()` en Python o `ad <- na_diferencial(motor)` en R. Consultar el contrato normativo [DIFERENCIAL_1_2.md](DIFERENCIAL_1_2.md) para formas, identificadores, dominios y errores. Los métodos de contexto estructurado incorporan las rutas nuevas en 1.2.0, sin fallback automático.


## Acceso a las operaciones de dinámica, control y estimación 1.3.0

La ampliación NA-H se consume desde Python mediante `NumAlg.schur`, `expm`, `sylvester`, `lyapunov`, `care` y `dare`. En R se utiliza `na_dinamica(motor, operacion, ...)`. La interfaz C23 está en [`dynamics.h`](../include/vmar_numalg/dynamics.h) y conserva los otros 52 símbolos públicos.

| Operación | Ecuación o resultado |
|---|---|
| Schur real | A = QTQᵀ, con T real cuasitriangular |
| Exponencial | exp(A) |
| Sylvester continua | AX + XB = C |
| Sylvester discreta | X − AXB = C |
| Lyapunov continua | AX + XAᵀ = −C |
| Lyapunov discreta | X − AXAᵀ = C |
| CARE | AᵀX + XA − XBR⁻¹BᵀX + Q = 0 |
| DARE | AᵀXA − X − AᵀXB(R+BᵀXB)⁻¹BᵀXA + Q = 0 |

CARE y DARE devuelven X, K y diagnósticos para la convención u = −Kx. El motor resuelve sistemas lineales y no forma inversas explícitas. Schur y exponencial matricial reciben matrices reales. Los detalles de memoria, errores, criterios y límites se documentan en el [informe NA-H](NA_H/Informe_1_3.md). La validación macOS quedó registrada en [acceptance_macos.md](../evidence/NA_H/acceptance_macos.md).
