# Ejemplos de utilización científica de NumAlg 1.2.0

Todos los ejemplos utilizan el motor C23. Instalar la biblioteca y los consumidores según el [README principal](../README.md).

| Ejemplo | Contenido |
|---|---|
| [`quickstart.c`](quickstart.c) | Producto interno exacto, LU, resolución y calidad con workspace explícito. |
| [`installed/`](installed/) | Consumidores CMake de la biblioteca instalada. `numalg_consumer`, `_B`, `_C`, `_D` generan evidencia de los bancos históricos; `numalg_quickstart` es un ejemplo de lectura. |
| [`python/todas_las_operaciones.py`](python/todas_las_operaciones.py) | Las 44 operaciones con datos y resultados nombrados. |
| [`R/todas_las_operaciones.R`](R/todas_las_operaciones.R) | Las mismas 44 operaciones con matrices, listas y vectores R. |
| [`NumAlg_1_0_0_Colab.ipynb`](NumAlg_1_0_0_Colab.ipynb) | Cuaderno histórico para instalar el ZIP 1.0.0 y explorar SVD y regularización. |
| [`../experiments/`](../experiments/) | Cinco experiencias de composición: EQUDIF/Vandermonde, curvatura, Hilbert, Jacobiano y Tikhonov. |

Ejecutar los scripts de alto nivel desde la raíz:

```sh
python examples/python/todas_las_operaciones.py
Rscript examples/R/todas_las_operaciones.R
```

En RStudio se puede usar `source("examples/R/todas_las_operaciones.R", encoding="UTF-8")` una vez instalada la biblioteca y configurada su ruta. Si se instaló el paquete R mediante `scripts/validar_R.sh`, agregar `build-evidence/R-library` a `.libPaths()` y localizar la biblioteca en `build-evidence/install` (ver README).

Los scripts exponen propiedades y resultados de ejemplo, pero no sustituyen las suites de aceptación ni las referencias científicas. El cuaderno se entrega preparado para Colab; no ha sido ejecutado en dicho servicio. La ejecución de las pruebas del paquete R 1.2.0 en macOS consta como aprobada; no se afirma una ejecución individual adicional de cada ejemplo R.

## NA-CX-01

[Python](python/estructuras.py), [R](R/estructuras.R), [C23](structured.c): tres dominios, resolución compleja, coordenadas polares, espectro hermítico y transporte de tangente dual. Ejecutar `sh scripts/validar_estructuras.sh` después de instalar el núcleo; el banco externo requiere NumPy.

## NA-AD-01

[C23](differential.c), [Python](python/diferencial.py), [R](R/diferencial.R), [Colab](NumAlg_1_2_0_Colab.ipynb). Ejecutar `sh scripts/validar_diferencial.sh` tras `scripts/validar_D.sh`; banco independiente sintético en `reference/NA12/`. El cuaderno y el consumidor R no se ejecutaron en el entorno Linux de entrega.
