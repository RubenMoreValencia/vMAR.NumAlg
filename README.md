# vMAR.NumAlg — Álgebra numérica científica

**Versión 1.3.0 · NA-H01–04 | C23 · R · Python | Filosofía DSNeuralRNAS**

Autor: **Dr. Rubén Alexander More Valencia** — Universidad Nacional de Piura, Perú.

## vMAR.NumAlg 1.3.0 · ampliación NA-H01–04

[Informe y contrato de la ampliación](docs/NA_H/Informe_1_3.md) · [Protocolo](docs/NA_H/protocolo.md) · [Ejemplo en C23](examples/lqr.c) · [Ejemplo en Python](examples/python/lqr.py)

Schur real, exponencial matricial, Sylvester y Lyapunov continuas y discretas, CARE y DARE. Ocho operaciones y tres símbolos nativos nuevos. Se conservan las 52 firmas públicas previas. La validación C23 en macOS pasó 18/18 pruebas Release y 18/18 pruebas ASan/UBSan. Python pasó 73/73 pruebas. R CMD check terminó con Status: OK y el contraste R verificó las ocho operaciones NA-H. El registro local omitió los bancos de rendimiento configurados con NA_RUN_BENCH=0 y NA_RUN_BENCH_C=0.

La validación reproducible se ejecuta desde RStudio con `source("scripts/validar_1_3.R", encoding="UTF-8")` o desde Terminal con `sh scripts/validar_1_3.sh`. Los recibos de la ejecución macOS y los contrastes NA-H se incluyen en `evidence/NA_H/`. El tarball R 1.2.0 permanece como distribución histórica. Los fuentes R 1.3.0 están en `bindings/R/` y pasaron `R CMD check`.

[English README](README.en.md) · [Presentación científica](docs/PRESENTACION.md) · [Catálogo de operaciones 1.3.0](docs/API.md) · [Ejemplos](examples/README.md) · [Resultados 1.2.0](docs/RESULTADOS_1_2_0.md) · [Licencia MIT](LICENSE)

## Antecedente 1.2.0 — NA-AD-01: álgebra diferencial y escalabilidad

Ampliación funcional del mismo motor: productos estructurados nativos C23 sin bloques duplicados, división escalar en tres álgebras, primitivas diferenciales elementales, múltiples tangentes, resolución dual mediante una sola LU reutilizada y QR sin pivoteo. Se mantienen las 44 operaciones originales y el protocolo FFI v1; la extensión añade diez identificadores de operación mediante dos funciones nativas y tres símbolos FFI propios (52 símbolos públicos totales). [Contrato diferencial](docs/DIFERENCIAL_1_2.md) · [Resultados 1.2.0](docs/RESULTADOS_1_2_0.md).

```python
from vmar_numalg import NumAlg
na = NumAlg(); ad = na.differential()
print(ad.unary('sin', [.5, 1.], [[1,0],[0,1]]))
print(ad.solve([[2,1],[1,3]], [[[1,0],[0,1]]], [[1],[2]], [[[0],[0]]]))
print(ad.qr([[1,10],[2,3],[3,4]], diagnostics=True))
print(ad.layout('solve_dual',128,128,4))
```

```r
library(vmar.numalg)
motor <- na_abrir(); ad <- na_diferencial(motor)
print(ad$unary("sin", c(.5,1), diag(2)))
```

**Evidencia Linux:** 17/17 Release y sanitizadores, 68 pruebas Python, 528 nuevos contrastes independientes, 1084 espectrales históricos reproducidos. En n=128 con cuatro RHS, solve dual observado 3,50× y reducción de buffers FFI de 73,18%; solve n=8 mostró regresión. El máximo consultable para solve pasa de 871 a 1740 (sin ejecutar esas dimensiones); FFI conserva 256 MiB. Banco NA-CX-01: 302/304 con las dos no convergencias conocidas.  No se incluye AD inversa general, GPU ni un integrador stiff general. Ejemplos: [C23](examples/differential.c), [Python](examples/python/diferencial.py), [R](examples/R/diferencial.R), [Colab](examples/NumAlg_1_2_0_Colab.ipynb).

**Validación de vMAR.NumAlg 1.3.0 en macOS (10/12/2026):** CTest Release 18/18 y ASan/UBSan 18/18; 55 símbolos; 73/73 pruebas Python; 198 controles NA-H (186 contrastes y 12 rechazos esperados); `R CMD check: Status: OK`; contraste R de las ocho operaciones; 230 valores FFI y 79 valores de composición coincidentes bit a bit. También se reprodujeron los 528 contrastes NA-AD-01, 1.084 comparaciones espectrales y los 302/304 casos aplicables del banco estructurado. Las dos no convergencias conocidas se conservan. Los bancos de rendimiento configurados en esta ejecución se omitieron. Véase [recibo macOS](evidence/NA_H/acceptance_macos.md).

## Histórico 1.1.0: representaciones estructuradas

La ampliación NA-CX-01 incorpora complejos cartesianos y polares escalares, duales y escindidos mediante pares de componentes y bloques reales. En 1.1.0 no modificó el núcleo 1.0.0 ni la FFI. [Contrato, ejemplos, evidencia y limitaciones](docs/ESTRUCTURAS_1_1.md). Python instalado: 60 pruebas PASS; banco independiente 302/304 (dos solicitudes de un caso de rango deficiente no convergen). En macOS, el investigador reprodujo 16/16 suites Release y ASan/UBSan, 60 pruebas Python, el mismo banco 302/304 y R CMD check: Status: OK (candidatura NA-CX-01). Véase [evidencia de la versión 1.1.0](docs/RESULTADOS_1_1_0.md). La evidencia histórica siguiente corresponde a 1.0.0.

## ¿Qué es NumAlg y qué aporta?

vMAR.NumAlg es una biblioteca de álgebra numérica que proporciona una infraestructura matemática propia para la investigación y el desarrollo de sistemas dinámicos, aprendizaje, geometría, cinemática y control dentro del ecosistema vMAR. Nace de la Filosofía DSNeuralRNAS (Dinámica de Sistemas, Regresores Neuronales y Arquitecturas Simples). Su propósito es resolver operaciones algebraicas reutilizables, conservando explícitamente sus contratos, precisión, condiciones de aplicación y evidencias.

No es un envoltorio de BLAS, LAPACK, NumPy o SciPy. El motor está implementado en C23; los consumidores R y Python llaman a ese mismo motor mediante una FFI versionada. Las bibliotecas externas se emplean para referencias independientes, no para resolver las operaciones del núcleo.

| Familia | Funciones | Capacidades |
|---|---:|---|
| A · Aritmética y álgebra | 20 | Productos internos, normas, distancia, operaciones vectoriales y matriciales, GEMV/GEMM y workspace. |
| B · Resolución numérica | 15 | LU, QR con pivoteo, Cholesky, sistemas triangulares, mínimos cuadrados, proyección, determinante logarítmico, condición y refinamiento. |
| C · Álgebra espectral | 9 | Autovalores simétricos, SVD económica, rango, pseudoinversa, espacios fundamentales, mínimos cuadrados generalizados y Tikhonov. |

Las 44 operaciones incluyen tres consultas de workspace. La biblioteca conserva tres símbolos FFI v1. NA-AD-01 añade cinco símbolos separados, para un total de 52. Los métodos `solve` (Python) y `na_solve` (R) son composiciones de LU y resolución, no símbolos matemáticos adicionales.

```mermaid
flowchart TD
  C[Consumidor C23] --> N[vMAR.NumAlg: núcleo C23]
  R[R / RStudio / Shiny] --> F[FFI histórica v1]
  P[Python / Jupyter / Colab] --> F
  R --> AD[Extensión FFI NA-AD-01]
  P --> AD
  F --> N
  AD --> N
  N --> A[Acumulación diádica exacta]
  N --> B[División de magnitudes exactas]
  N --> S[Mantisa y exponente separados]
  A --> E[Álgebra y factorizaciones]
  B --> E
  S --> E
  E --> X[Resolución, diagnóstico y regularización]
```

## Tres fundamentos aritméticos propios

1. **Acumulación diádica exacta.** Los datos binary64 finitos se representan en una escala entera común; las reducciones de A redondean al final según su contrato. Un producto interno como `(1e16 + 1 - 1e16)` puede recuperar el uno que se perdería con sumas secuenciales redondeadas.
2. **División de magnitudes exactas.** Se conserva el numerador de la sustitución triangular o el diagnóstico antes de redondear el cociente, evitando perder información por desbordamientos o subdesbordamientos intermedios.
3. **Mantisa y exponente separados.** Las transformaciones espectrales y regularizadas pueden componer magnitudes de rango extremo. No se promete redondeo exacto de toda factorización: se evalúan sus invariantes, residuos y tolerancias.

La versión 1.0.0 optimiza el acumulador exacto: conserva sus 134 bloques de 32 bits, pero materializa hasta cinco bloques del producto temporal y limita los recorridos innecesarios. No cambia las 44 firmas ni los contratos matemáticos de la versión D-HF2.

## Primeros pasos: motor nativo

Requisitos: compilador con soporte de C23 (se ha utilizado Clang), CMake >= 3.21 con soporte efectivo del estándar en el compilador elegido, y entorno IEEE-754 binary64 con redondeo al más cercano, empate a par y subnormales habilitados. Linux x86_64 y macOS son los entornos de trabajo del proyecto; ARM/Apple Silicon físico y Windows no están certificados. Desde la raíz de esta carpeta:

```sh
cmake -S . -B build -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure
cmake --install build --prefix "$PWD/stage"
```

En CLion, abrir `CMakeLists.txt` de la carpeta raíz. Para reproducir la configuración macOS utilizada durante los hitos previos, antes de configurar CMake se puede establecer `export MACOSX_DEPLOYMENT_TARGET=15.7`.

### Consumidor C23

```c
#include <stdio.h>
#include <vmar_numalg/numalg.h>
int main(void) {
    const double x[] = {1e16, 1, -1e16}, y[] = {1, 1, 1};
    double out;
    vmar_na_status st = vmar_na_dot(
        (vmar_na_vec){x, 3, 1, 3},
        (vmar_na_vec){y, 3, 1, 3}, &out);
    if (st != VMAR_NA_OK) return 1;
    printf("%.17g\n", out); /* 1 */
    return 0;
}
```

La API nativa permite vistas con strides, capacidades explícitas y workspace administrado por el llamador. Ejemplo de integración CMake en un proyecto separado:

```cmake
find_package(vmar_numalg CONFIG REQUIRED)
target_link_libraries(mi_programa PRIVATE vmar::vmar_numalg)
```

Configurar el consumidor con `-DCMAKE_PREFIX_PATH=/ruta/absoluta/stage`. En esta distribución se incluyen consumidores independientes:

```sh
cmake -S examples/installed -B consumer-build -DCMAKE_PREFIX_PATH="$PWD/stage" -DCMAKE_C_COMPILER=clang
cmake --build consumer-build
./consumer-build/numalg_quickstart
```

### Python (>= 3.10)

El wheel es un consumidor portable Python, **no contiene** el motor binario. Instalar primero el motor C23 como en los pasos anteriores y seleccionar su archivo compartido:

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install --no-deps distribution/python/vmar_numalg-1.3.0-py3-none-any.whl
# Linux: libvmar_numalg.so; macOS: libvmar_numalg.dylib
export VMAR_NUMALG_LIBRARY_PATH="$(find "$PWD/stage" -type f \( -name libvmar_numalg.so -o -name libvmar_numalg.dylib \) | head -n 1)"
python examples/python/todas_las_operaciones.py
```

```python
from vmar_numalg import NumAlg
na = NumAlg()
print(na.dot([1e16, 1, -1e16], [1, 1, 1]))  # 1.0
A = [[4, 1], [1, 3]]
print(na.solve(A, [7, -1]))  # [[2.0], [-1.0]]
F = na.svd([[1, 1, 0], [0, 0, 2]])
print(na.lstsq(F, [2, 4]))  # aproximadamente [[1], [1], [2]]
print(na.basis(F, space="right_null"))
```

No es necesario NumPy para utilizar la API. Las matrices se representan como listas de filas, las permutaciones comienzan en cero y las funciones de resolución devuelven matrices incluso para un RHS vectorial. El cuaderno [NumAlg 1.0.0 en Colab](examples/NumAlg_1_0_0_Colab.ipynb) es histórico y requiere el ZIP original 1.0.0; para 1.2.0 usar [el cuaderno actualizado](examples/NumAlg_1_2_0_Colab.ipynb) (no ejecutado en Colab), `examples/python/diferencial.py` y `examples/python/estructuras.py`.

### R y RStudio (R >= 4.2)

El paquete R fuente `bindings/R` consume la biblioteca C23 instalada. Para la instalación básica, desde la raíz, con `VMAR_NUMALG_LIBRARY_PATH` configurada al archivo de `stage` anterior:

```sh
R CMD INSTALL bindings/R
```

En RStudio (ajustar el directorio de trabajo a la raíz de esta distribución):

```r
biblioteca <- list.files("stage", pattern = "^libvmar_numalg\\.(dylib|so)$",
                         recursive = TRUE, full.names = TRUE)
stopifnot(length(biblioteca) == 1L)
Sys.setenv(VMAR_NUMALG_LIBRARY_PATH = normalizePath(biblioteca))
library(vmar.numalg)
motor <- na_abrir()
na_dot(motor, c(1e16, 1, -1e16), rep(1, 3)) # 1
A <- matrix(c(4, 1, 1, 3), 2, byrow = TRUE)
na_solve(motor, A, c(7, -1)) # matriz columna (2, -1)
J <- matrix(c(1, 1, 0, 0, 0, 2), 2, byrow = TRUE)
F <- na_svd(motor, J)
na_lstsq(motor, F, c(2, 4))
```

Para documentación generada formalmente, pruebas testthat, instalación aislada y `R CMD check`, usar el procedimiento de validación reproducible de la sección siguiente. La API R de alto nivel convierte las permutaciones a base uno, a diferencia del protocolo FFI plano. Las cadenas de error mantienen la ortografía española mediante escapes Unicode portables. El ejemplo [todas las operaciones en R](examples/R/todas_las_operaciones.R) acompaña la API.

## Nuevas capacidades NA-CX-01 (1.1.0)

```python
from vmar_numalg import NumAlg
na = NumAlg()
cx = na.structured("complex")
A = cx.cartesian([[1+1j, 0], [0, 2-1j]])
b = cx.cartesian([[3+1j], [1+3j]])
print(cx.solve(A, b).as_complex())  # aproximadamente [[2-1j], [-0.2+1.4j]]
print(cx.to_polar(cx.from_polar(5, 0.9272952180016122)))
dual = na.structured("dual")
x = dual.pair([[3]], [[1]])
print(dual.gemm(x, x))  # 9 + 6 epsilon
```

```r
library(vmar.numalg)
motor <- na_abrir()
cx <- na_estructurada(motor, "complex")
A <- cx$cartesian(diag(c(1+1i, 2-1i)))
b <- cx$cartesian(matrix(c(3+1i, 1+3i), 2, 1))
print(cx$as_complex(cx$solve(A, b)))
dual <- na_estructurada(motor, "dual")
x <- dual$pair(matrix(3, 1, 1), matrix(1, 1, 1))
print(dual$gemm(x, x))
```

El dominio `split` completa los tres contextos. Para probarlos después de instalar el motor: `sh scripts/validar_estructuras.sh`. El banco externo requiere NumPy y registra expresamente la no convergencia de dos solicitudes sobre `deficient9`. Los ejemplos completos están en [Python](examples/python/estructuras.py), [R](examples/R/estructuras.R) y [C23 directo](examples/structured.c). La versión 1.2.0 conserva las 44 operaciones y FFI v1, e incorpora una extensión nativa para aritmética estructurada y diferencial. Los caminos históricos por bloques se mantienen explícitamente. [Contratos y límites](docs/ESTRUCTURAS_1_1.md).

## ¿Qué problemas puede resolver?

- **Resolución de sistemas lineales:** factorizar una vez y resolver múltiples términos independientes. El refinamiento conserva únicamente correcciones que disminuyen estrictamente el error hacia atrás publicado.
- **Geometría del aprendizaje:** estudiar espectros de Hessianas simétricas, direcciones principales y condición numérica, sin sustituir el entrenamiento neuronal.
- **Problemas inversos y datos perturbados:** pseudoinversa y Tikhonov; seleccionar explícitamente el umbral de rango o el parámetro de regularización. No hay selección automática de lambda.
- **Cinemática y sistemas articulados:** calcular soluciones de norma mínima y movimientos de espacio nulo sobre Jacobianos. Es un fundamento algebraico, no un controlador ni un robot completo.
- **Composición diferencial:** recuperar pesos de Vandermonde y operar sobre trayectorias obtenidas por vMAR.EQUDIF. Los experimentos de composición también utilizan la rutina de curvatura de vMAR, con fuentes de procedencia sellada.

[Guía completa, ejemplos de las 44 funciones y convenciones de factores](docs/API.md).

## Resultados científicos y rendimiento históricos — 1.0.0

Los tiempos son medianas de mediciones Linux x86_64 pareadas entre D-HF2 y la optimización incorporada, con 5 calentamientos y 20 repeticiones por escenario. No son comparaciones de superioridad frente a BLAS/LAPACK ni resultados universales.

| Operación | D-HF2 | 1.0.0 | Aceleración |
|---|---:|---:|---:|
| Producto interno, n=16 384 | 1.048 ms | 0.259 ms | 4.05× |
| Norma L2, n=16 384 | 1.055 ms | 0.207 ms | 5.09× |
| GEMM 128×128 | 128.880 ms | 38.514 ms | 3.35× |
| QRCP 64×32 | 4.508 ms | 1.008 ms | 4.47× |
| SVD 32×32 | 71.406 ms | 46.372 ms | 1.54× |

También se observaron regresiones de tiempo en algunos casos (LU 32×32 y Cholesky 32×32); se conservan en los CSV. La equivalencia se verificó sobre 262 144 transiciones del acumulador, 4096 redondeos y 2521 raíces cuadradas. Los experimentos no constituyen una demostración exhaustiva de toda entrada posible.

| Control | Evidencia 1.0.0 Linux |
|---|---:|
| CTest Release / ASan+UBSan / mantisa binary64 | 16/16 en cada configuración |
| Regresión histórica A–D | 2348/2348 |
| Contrastes espectrales externos | 1084/1084 |
| Python instalado | 52/52 pruebas |
| Comparación directa C23–FFI–Python | 52 solicitudes, 230 valores bit a bit |
| Composición C23–Python | 5 experiencias, 79 valores bit a bit |
| D-HF2 vs 1.0.0 | CSV FFI y nueve estados Hilbert idénticos |

Los datos, parches y registros originales se conservan en [`evidence/Final_linux`](evidence/Final_linux/). La versión D-HF2 anterior fue validada en macOS, Python y RStudio por el investigador, con `R CMD check: Status: OK`, 52 solicitudes/230 valores R–FFI y cinco experiencias/79 valores. **La ejecución macOS de NA-CX-01 reprodujo el mismo núcleo optimizado sin cambios, incluidos sanitizadores y R CMD check.** Las evidencias históricas no se presentan como si correspondieran a una nueva ejecución R.

## Validación reproducible de esta distribución

Tras instalar el motor con `scripts/validar_D.sh`, ejecutar `sh scripts/validar_diferencial.sh` para los nuevos ejemplos y bancos; NumPy/SciPy solo como referencias.

Desde la raíz:

```sh
# macOS; Linux: sha256sum -c SHA256SUMS
shasum -a 256 -c SHA256SUMS
# Activar un entorno Python con NumPy/SciPy para referencias externas,
# no para el motor ni para el consumidor de uso ordinario.
NA_EXTERNAL_B=1 NA_EXTERNAL_C=1 sh scripts/verificar_oraculos_D.sh
NA_COMPARE_SCIPY=1 NA_COMPARE_SPECTRAL=1 NA_VALIDATE_R=0 CC=clang sh scripts/validar_D.sh
NA_COMPARE_SPECTRAL=1 CC=clang sh scripts/validar_mantisa64.sh
# Con R, Rscript, roxygen2 y testthat disponibles:
sh scripts/validar_R.sh
```

En una máquina sin las dependencias de referencia, se pueden omitir los indicadores externos, pero los controles omitidos no se contabilizan como aprobados. Instalar roxygen2 y testthat con `install.packages(c("roxygen2", "testthat"))` si faltan. El script R reconstruye formalmente la documentación en una copia temporal, instala en `build-evidence/R-library`, ejecuta `R CMD check` y genera el tarball `build-evidence/vmar.numalg_1.3.0.tar.gz` solo al superar la comprobación. Los `.Rd` se regeneran desde las etiquetas roxygen en una copia temporal. El registro macOS 1.3.0 confirma `R CMD check: Status: OK`.

Para utilizar desde RStudio el paquete instalado por ese procedimiento (en lugar de la instalación `stage`):

```r
# Desde el directorio raíz de vMAR.NumAlg:
.libPaths(c(file.path(getwd(), "build-evidence", "R-library"), .libPaths()))
lib <- list.files("build-evidence/install", pattern = "^libvmar_numalg\\.(dylib|so)$",
                  recursive = TRUE, full.names = TRUE)
stopifnot(length(lib) == 1L)
Sys.setenv(VMAR_NUMALG_LIBRARY_PATH = normalizePath(lib))
source("examples/R/todas_las_operaciones.R", encoding = "UTF-8")
```

La carpeta histórica `evidence/publicacion/` registra la instalación limpia adicional efectuada al preparar la entrega 1.0.0: 16/16 CTest, 52/52 pruebas del wheel reconstruido, 230 valores diferenciales y ejecución de los ejemplos C23 y Python (44/44 operaciones). Los registros de sanitizadores y mantisa binary64 se conservan de MP-F2-Final, pues los archivos del motor y sus envolturas no cambiaron durante el empaquetado.

Los benchmarks se pueden ejecutar separadamente. Los controles de escala 128/256 espectral y coste sistemático de FFI son investigación de versiones posteriores, no promesas de rendimiento de 1.0.0. Véase [reproducción de optimizaciones](docs/RESULTADOS_1_0_0.md).

## Contratos y alcance

- [Contrato A](docs/CONTRATOS_A.md), [contrato B](docs/CONTRATOS_B.md), [contrato C](docs/CONTRATOS_C.md), [FFI v1](docs/FFI_V1.md) y [catálogo de transporte](docs/FFI_OPERATIONS.csv).
- API nativa con workspace explícito; FFI con asignación temporal administrada y cota de 256 MiB de buffers contabilizados (no memoria total del proceso). Sin sustitución silenciosa por solvers externos.
- Factores vinculados a la matriz y política que los originaron; no se autentican automáticamente. Los campos diagnósticos no disponibles se distinguen mediante máscaras. No interpretar un campo cero como medición si su bit no está disponible.
- Rango operacional dependiente del umbral explícito; la pseudoinversa corresponde al modelo retenido. SVD económica y autovalores reales simétricos; el contexto complejo admite valores propios hermíticos por realificación. La versión 1.3.0 incorpora Schur real para matrices generales. No expone una salida compleja directa de Schur ni certifica precisión uniforme para espectros mal condicionados. Tikhonov exige lambda positiva.
- Sin promesa de identidad bit a bit de todos los factores entre arquitecturas. Los contratos exactos se aplican donde están definidos, y los estables se contrastan mediante invariantes y tolerancias.

## Organización de la distribución

| Ruta | Contenido |
|---|---|
| `src/`, `include/` | Motor C23 y contratos públicos |
| `bindings/python/`, `distribution/python/` | Consumidor Python fuente y wheel 1.3.0 |
| `bindings/R/`, `distribution/R/` | Fuentes R 1.3.0 con `R CMD check: Status: OK`; tarball 1.2.0 histórico |
| `examples/` | Consumidores C23, ejemplos de todas las operaciones R/Python y Colab |
| `experiments/` | Composiciones científicas y fuentes fijadas |
| `tests/`, `reference/` | Pruebas y oráculos independientes |
| `benchmarks/`, `evidence/` | Mediciones y resultados reproducibles |
| `scripts/`, `tools/` | Construcción, contrastación y generación reproducible |
| `docs/` | Especificaciones, documentación y resultados |

## Evolución, autoría y licencia

MP-F2-Final entregó 1.0.0, NA-CX-01 la versión 1.1.0, NA-AD-01 la versión 1.2.0 y NA-H01–04 la versión 1.3.0 en el mismo repositorio. MP-RG-001 conserva la consulta de fuentes oficiales antes de nuevas ampliaciones. MP-RG-002 establece que la investigación posterior se incorpore por versionado: correcciones compatibles 1.0.x, ampliaciones compatibles 1.x.0 y cambios incompatibles 2.0.0. Se preserva el protocolo FFI v1 y las firmas públicas de la versión; no se ofrece garantía de ABI binaria entre plataformas o compiladores no validados.

**Referencia sugerida:** More Valencia, R. A. (2026). *vMAR.NumAlg: Numerical Algebra for Dynamics, Control and Estimation (versión 1.3.0)* [Software]. Filosofía DSNeuralRNAS, Universidad Nacional de Piura. Véase [CITATION.cff](CITATION.cff). Sin DOI asignado en esta distribución.

Licencia [MIT](LICENSE); las fuentes fijadas de los experimentos mantienen sus licencias originales. La publicación 1.3.0 en GitHub queda registrada en el commit de la rama `main`. Consultar [PUBLICACION.md](docs/PUBLICACION.md) para los detalles de fuente y licencia. La versión 1.3.0 se publica en la rama `main`. Se distribuyen las fuentes C23, los consumidores R y Python y el wheel Python. El tarball R 1.2.0 es histórico. No se declara publicación en CRAN ni PyPI.
