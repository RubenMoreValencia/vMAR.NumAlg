# vMAR.NumAlg 1.3.0 · Informe de publicación

**Ampliación algebraica para sistemas dinámicos, control y estimación**  
Filosofía DSNeuralRNAS · MP-F5 → MP-F6 · 11 de diciembre de 2026  
Investigador responsable del proyecto · Dr. Rubén Alexander More Valencia

## 1. Cómo reproducir la entrega

El ZIP contiene una carpeta vMAR.NumAlg independiente. Extraer en una ubicación de trabajo nueva para conservar la versión aceptada. Abrir CMakeLists.txt en CLion o seleccionar la raíz de la carpeta en RStudio. Para ejecutar la validación completa en macOS se requieren Clang compatible con C23, CMake y CTest, R ≥4.2, roxygen2, testthat, Python ≥3.10 con pip, NumPy y SciPy. Estos dos últimos se usan como referencias externas.

Desde la raíz en RStudio ejecutar

```r
source("scripts/validar_1_3.R", encoding = "UTF-8")
```

La ruta equivalente en Terminal es `sh scripts/validar_1_3.sh`. El flujo crea build-evidence, instala en rutas privadas, ejecuta los consumidores, regenera la documentación R en una copia, construye el paquete y exige R CMD check con Status: OK. Revisar R_00check.log, R_NA_H.log, NA_H.csv y NA_H_scale.csv. El tarball 1.2.0 de distribution/R queda como antecedente. Para 1.3.0 usar los fuentes de bindings/R. La rueda Python 1.3.0 incluida requiere la biblioteca nativa compilada y VMAR_NUMALG_LIBRARY_PATH. El archivo de distribución no incorpora un binario específico de Linux o macOS.

## 2. Decisión de alcance y base

El investigador autorizó conjuntamente NA-H01–04, incluida la síntesis LQR desde la primera versión de CtrlMov. NA-H05 permanece condicionado. Se mantiene el Plan Maestro de 08/12 y la ficha 04 de DEH-vMAR 1.0 de 10/12. El álgebra y sus diagnósticos pertenecen a NumAlg. EQUDIF define los modelos y entradas. CtrlMov determina los pesos, la política, el muestreo, la saturación y la aplicación de la acción. La entrega no modifica otras bibliotecas ni cambia sus dependencias.

Base MIT [NumAlg 1.2.0 fijada](https://github.com/RubenMoreValencia/vMAR.NumAlg/tree/695af3e311f42e9b931d9541d01bc447bd61f5cf) y [revisión documental](https://github.com/RubenMoreValencia/vMAR.NumAlg/tree/f08330ea2ebb220c6b260ba9d641f6f96c79d461). Coinciden los 23 archivos de src e include en ambos manifiestos. Se recuperaron los 14 documentos actualizados antes de integrar los de la candidata. El núcleo previo conserva sus algoritmos. Se separaron sentencias en differential.c y en pruebas y ejemplos para compilar con GCC estricto. Las versiones de software 1.3.0 y de la nueva interfaz H v1 son independientes. La versión 1.3.0 se integra en la rama main. El registro de macOS del investigador respalda los gates descritos a continuación.

## 3. Implementación matemática

| Bloque | Procedimiento y criterio |
|---|---|
| H01 | Escalamiento por potencia de dos, reducción ortogonal a Hessenberg y pasos QR implícitos con desplazamiento simple o doble de Francis. A=QTQᵀ. Pares conjugados contiguos, parte imaginaria positiva primero. Medir reconstrucción relativa y ortogonalidad. |
| H02 | Exponencial real de matriz adimensional mediante Padé [13/13], escalado por norma 1, solución LU multicolumna de (V−U)Y=V+U y cuadrados sucesivos. El residuo corresponde a la resolución racional previa a los cuadrados. El error de la exponencial se contrasta externamente. |
| H03 | Schur de A y Bᵀ y sustitución descendente por pares de bloques de hasta cuatro incógnitas con pivoteo completo. Sin operador global de Kronecker. El pivote local relativo mínimo informa cancelación en los bloques, sin estimar la condición global. |
| H04 | Problema LQR real estándar de horizonte infinito. Comprobación de pesos por complementos de Schur con pivoteo, prueba numérica de rango PBH en modos críticos, transformación de Cayley para CARE y duplicación estructurada para ambas familias. Resolver con LU del bloque B histórico. Evaluar semidefinitud de X, residuo y polos del lazo cerrado. |

### Ecuaciones de H03

Para A de orden n, B de orden m y X,C de n×m, las ecuaciones son AX+XB=C y X−AXB=C. Requieren respectivamente que ninguna suma de autovalores sea cero y ningún producto sea uno. Lyapunov usa C simétrica, AX+XAᵀ=−C y X−AXAᵀ=C. Para la forma dual, suministrar Aᵀ. Se exige simetría exacta de la entrada. En el piloto se conserva el CSV original y se proyecta C sobre (C+Cᵀ)/2 al preparar las referencias de Lyapunov por el redondeo de los productos. El residuo en norma Frobenius se divide por (‖A‖+‖B‖)‖X‖+‖C‖ en continuo o (1+‖A‖‖B‖)‖X‖+‖C‖ en discreto. Si el denominador es nulo se usa uno. No se devuelve una solución de mínimos cuadrados cuando se detecta singularidad.

### CARE y DARE

A es n×n, B es n×m, Q es n×n simétrica semidefinida positiva y R es m×m simétrica definida positiva. El coste usa xᵀQx+uᵀRu. Se excluyen el término cruzado, sistemas descriptor y pesos indefinidos. Las ganancias K tienen dimensión m×n y la convención es u=−Kx.

- CARE resuelve AᵀX+XA−XB R⁻¹BᵀX+Q=0. Se obtiene K resolviendo RK=BᵀX.
- DARE resuelve AᵀXA−X−AᵀXB(R+BᵀXB)⁻¹BᵀXA+Q=0. Se obtiene K resolviendo (R+BᵀXB)K=BᵀXA.

Las inversas expresan la formulación matemática. El código resuelve sistemas lineales. PBH examina el rango de [A−λI,B] y [Aᵀ−λI,Q] con tolerancia relativa para modos próximos a la frontera o inestables. La segunda prueba usa que Q y su raíz positiva tienen el mismo núcleo. El margen continuo es −max Re λ(A−BK) y el discreto es 1−ρ(A−BK). El margen debe superar 128·ε·n·max(1,‖A−BK‖F). El denominador del residuo suma las normas de los términos Q, AᵀX y X(A−BK) en continuo, o Q, AᵀX(A−BK) y X en discreto. Se acepta hasta 10⁻⁹. La primera comprobación de CARE detectó un signo incorrecto en la transformación de Cayley. Se corrigió antes de repetir los contrastes y generar las evidencias incluidas.

## 4. API y memoria

Cabecera include/vmar_numalg/dynamics.h y fuente src/dynamics.c. vmar_nah_layout devuelve los cuatro tamaños en elementos. Son entrada, salida con seis diagnósticos, espacio double y espacio size_t. vmar_nah_run recibe buffers prestados, contiguos por filas, sin solapamiento y con tamaños exactos de entrada y salida. Las matrices se concatenan en el orden indicado. El usuario dimensiona el trabajo antes de llamar. La interfaz nativa deposita el resultado en memoria de trabajo y copia la salida tras el éxito. No se altera la interfaz histórica de vistas con strides. La nueva vía empaquetada no acepta strides arbitrarios.

| ID | Python | R con na_dinamica | Entrada → salida |
|---|---|---|---|
| 1 | schur | schur | A → Q,T,wr,wi |
| 2 | expm | expm | A → exp(A) |
| 3 / 4 | sylvester, discrete=False / True | sylc / syld | A,B,C → X |
| 5 / 6 | lyapunov, discrete=False / True | lyapc / lyapd | A,C → X |
| 7 / 8 | care / dare | care / dare | A,B,Q,R → X,K |

Para 1, 2, 5 y 6 fijar m=n. El sufijo de salida contiene iteraciones acumuladas, cuadrados, residuo, ortogonalidad, razón de pivote y margen. Los campos no aplicables valen cero. El presupuesto es por proceso iterativo, con 4096 por defecto en los consumidores. vmar_nah_ffi_v1 recibe siete enteros de 32 bits (10000, operación, n, m, presupuesto, tamaño entrada, tamaño salida), dos buffers double y un estado separado. Esta vía reserva y libera el trabajo. No comparte el catálogo de 44 operaciones históricas. Los códigos 1–14 conservan sus nombres previos, 15 señala fallo de reserva FFI. El error 13 agrupa singularidad numérica, PBH, residuo o estabilidad inaceptables. El 14 indica agotamiento del presupuesto.

## 5. Evidencia y límites de aceptación

La primera validación independiente se ejecutó en Linux x86-64 con GCC 14.2 y Python 3.12.16, NumPy 2.3.5 y SciPy 1.17.0. La reproducción de aceptación se ejecutó en macOS desde RStudio y compiló con CMake/CTest. Las cifras de macOS proceden del registro entregado por el investigador. Los bancos de rendimiento configurados con NA_RUN_BENCH=0 y NA_RUN_BENCH_C=0 se omitieron en esa ejecución. Consultar evidence/NA_H/acceptance_macos.md y los recibos Linux.

| Control | Resultado reproducido |
|---|---|
| G0 | Fuentes, licencia y comparación con 1.2.0 documentadas. |
| G1 | Ocho operaciones, tres símbolos aditivos, 52 símbolos previos conservados. |
| G2 | 198/198 casos de reference/H/oracle.py. Son 186 contrastes y 12 rechazos previstos. Entre los positivos hay 44 contrastes de Riccati, 22 por familia. |
| G3 | macOS CMake/CTest 18/18 Release y 18/18 ASan+UBSan. Consumidores C instalados: 10/10, 15/15 y 13/13. Símbolos 55/55. Se verificaron además 52/52 solicitudes y 230 valores bit a bit del FFI histórico. |
| G4 | Python 73/73. R CMD check con Status: OK. Contraste en R de las ocho operaciones NA-H. Composición con vMAR y EQUDIF, 5/5 experiencias y 79 valores coincidentes tanto en Python como en R. |
| Regresión científica | 528/528 contrastes diferenciales y 1084/1084 espectrales. El banco estructurado conserva 302/304, con deficient_rank9 y deficient_pinv9 sin convergencia. |
| Alcance de la reproducción | Los bancos de rendimiento locales se omitieron según configuración. Las dos solicitudes `deficient9` conservan el estado ERR_NO_CONVERGENCE dentro del resultado histórico 302/304. |

En los 40 ejemplos aleatorios de Riccati el máximo residuo normalizado fue 1,121×10⁻¹². La mayor discrepancia combinada de X, K y margen respecto a SciPy fue 1,4874×10⁻¹¹. El script agrega cuatro ejemplos de Riccati de estructura conocida. No hay garantía uniforme de precisión hacia adelante en problemas muy mal condicionados. El control PBH usa rangos numéricos. Las matrices con escalas extremas o modos casi marginales pueden exigir otro escalado o terminar con error.

### Escalabilidad observada

Banco scale_full.csv con 40 combinaciones. Una ejecución de calentamiento y mediana de cinco, incluyendo empaquetado Python. El espacio de trabajo es la reserva solicitada al motor, sin contar entradas, salidas, intérprete ni memoria total del proceso. Los máximos son dimensiones ejecutadas para esta muestra.

| Operación | Orden mayor | Mediana en ms | Bytes de trabajo |
|---|---:|---:|---:|
| Schur | 512 | 5778,70 | 12 911 232 |
| Exponencial | 128 | 171,93 | 5 063 296 |
| Sylvester continua / discreta | 128 | 53,48 / 56,80 | 2 048 640 |
| Lyapunov continua / discreta | 128 | 35,91 / 38,66 | 2 048 640 |
| CARE / DARE, dos entradas | 64 | 644,30 / 323,49 | 1 614 464 |

### Ejemplo de transferencia a CtrlMov

El doble integrador continuo usa A=[[0,1],[0,0]], B=[[0],[1]], Q=I y R=[1]. El consumidor C recuperó K=[1,√3], margen 0,8660254 y residuo 7,11×10⁻¹⁷. Con h=0,1 y retención de orden cero, el ejemplo Python obtuvo Ad=I+hA y Bd=(h²/2,h)ᵀ. Para el coste discreto Q=I, R=[1], DARE dio K=[0.91707456, 1.63559619] y margen 0,08292544. Desde (1,0), tras 200 pasos, la posición fue −5,40×10⁻⁸ y la velocidad 3,31×10⁻⁸. Es una prueba numérica de consumo. La discretización de la planta no implica equivalencia de ambos costes.

**Dictamen de entrega.** vMAR.NumAlg 1.3.0 se publica tras validar en macOS C23, Python y R. NA-H05 sigue condicionado a Opt o Contact. El registro no reporta ejecución de los bancos de rendimiento locales. Los locks de consumidores se mantienen en sus revisiones aceptadas hasta validar cada composición que requiera una actualización.
