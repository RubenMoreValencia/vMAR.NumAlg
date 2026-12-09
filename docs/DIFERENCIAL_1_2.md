# NA-AD-01 — Contrato de álgebra diferencial y estructurada

**vMAR.NumAlg 1.2.0 · Dr. Rubén Alexander More Valencia · Filosofía DSNeuralRNAS.**
Base publicada 1.1.0: `17354ddd508e7dfa7843eb9b082df02ee26ec022`. Se preservan los 44 contratos y los 47 símbolos previos. Se añaden dos funciones nativas de transporte de operaciones estructuradas y tres símbolos de la extensión FFI. No se crea otro motor. `src/exact.c`, `src/ffi.c` y el protocolo FFI v1 permanecen idénticos. `src/linear.c` comparte la ruta Householder entre QRCP y QR sin pivoteo, y expone internamente (no como símbolo público) el cociente de magnitudes exactas. El encabezado agregador añade `differential.h`.

## MF01–MF06

- MF01: pares A=B+jC, j²=s, s=-1,0,+1. GEMM directa con una reducción diádica exacta por componente y sin bloques duplicados. Para s=0 no se acumula C·E en el valor. Suma, resta, conjugación y división escalar. GEMV es GEMM con p=1; multiplicación escalar es GEMM 1×1. La división usa (ac−sbd,bc−ad)/(c²−sd²), con numeradores y denominador diádicos exactos; divisores de cero producen ERR_ZERO_PIVOT. Resolución compleja/escindida y SVD compleja conservan el camino por bloques.
- MF02: funciones elementales duales nativas. Se propagan valores y tangentes por reglas de cadena; el valor de la función y las tangentes quedan sujetos a binary64/libm. No se declara redondeo correcto universal de trascendentes ni diferenciación de un programa arbitrario. 
- MF03: k direcciones por llamada. Plano 0 valor, planos 1..k tangentes; las operaciones escalares y GEMM aplican J·V. Para un Jacobiano completo aún son necesarias las direcciones independientes correspondientes. No hay un grafo AD, un tape, modo inverso ni GPU. 
- MF04: para A invertible, una factorización LU original. Resolver Ax=b, después A·dx_i=db_i−dA_i·x con los mismos factores. Cada término derecho tangente se redondea tras una reducción exacta. La solución y sus tangentes tienen calidad numérica, no exactitud algebraica infinita. Sin pseudoinversa implícita ni fallback. 
- MF05: QR económica sin pivoteo: A=QR, Q de m×min(m,n), R de min(m,n)×n. Transformaciones Householder compartidas; diagonales no negativas (cero puede conservar signo IEEE); no permutación. No declara rango por las diagonales. Diagnósticos opcionales Python/R: ||A−QR||F/||A||F (norma absoluta si A=0) y ||QᵀQ−I||F, compuestos con el mismo motor. No incluye integrador variacional general.
- MF06: consulta previa de tamaños de buffers y bytes FFI; memoria del núcleo administrada por el llamador. Extensión separada de los 44 identificadores antiguos. Cota FFI conservada: 268435456 bytes contabilizados por solicitud, no RSS ni memoria total de R/Python. No se añade un límite artificial al núcleo nativo fuera de los tamaños/capacidades representables; las dimensiones del nuevo protocolo son int32. El método histórico sigue disponible explícitamente (`gemm_blocks`, `solve_blocks`); una incidencia nativa no provoca una sustitución automática.

## Protocolo C23 y extensión FFI

`include/vmar_numalg/differential.h` es la especificación de firmas. `request[6]={op,m,n,p,context,k}`; las longitudes de a,b,out están expresadas en doubles, y las de workspace en doubles e índices size_t. Todas las matrices empaquetadas por filas. Los planos de cada objeto son contiguos, nunca intercalados. Las dimensiones m,n y k son enteros positivos; p es positivo salvo potencia entera, donde p es el exponente. Se comprueba el entorno binary64 nearest-even y subnormales activos; entradas finitas, capacidades y overflow antes de leer los datos. Los buffers y metadatos deben ser válidos, alineados y permanecer inmutables durante la operación. Las entradas pueden solaparse entre sí, pero no con salida ni workspace. Se verifica conservadoramente el intervalo completo declarado, incluidos padding y capacidades adicionales. Salidas públicas atómicas: se confirman solo al terminar con éxito; workspace puede cambiar. Estado en puntero separado de todos los demás argumentos. No hay asignación interna en `vmar_na_ad_run`. La FFI sí administra staging y workspace, aplica la cota antes de asignar y propaga los estados 0..16 ya conocidos. `vmar_na_ad_ffi_abi` devuelve 10000 para este protocolo independiente; el ABI original `vmar_na_ffi_abi_v1` sigue devolviendo 10000 sin cambios.

| op | Operación | m,n,p | context | k | a,b → out (doubles) |
|---:|---|---|---|---|---|
|1|add|m,n,1|s|1|2mn,2mn → 2mn|
|2|sub|m,n,1|s|1|2mn,2mn → 2mn|
|3|conjugate|m,n,1|s|1|2mn,0 → 2mn|
|4|gemm|m,n,p|s|1|2mn,2np → 2mp|
|5|divide|1,1,1|s|1|2,2 → 2|
|6|solve_dual|m=n,n,p|0|k|(k+1)n²,(k+1)np → (k+1)np|
|7|unary|m,1,p|función|k|(k+1)m,0 → (k+1)m|
|8|binary|m,1,1|función|k|(k+1)m,(k+1)m → (k+1)m|
|9|qr|m,n,1|0|1|mn,0 → mq+qn, q=min(m,n)|
|10|gemm_dual|m,n,p|0|k|(k+1)mn,(k+1)np → (k+1)mp|

`vmar_na_ad_layout` entrega `[a,b,out,workspace_doubles,workspace_indices]`. La consulta FFI `vmar_na_ad_ffi_layout` retorna los primeros tres como int32 y recursos `[workspace_doubles,workspace_indices,ffi_bytes]` como doubles exactos dentro de la cota. `ffi_bytes=8*(a+b+out+workspace_doubles)+sizeof(size_t)*workspace_indices`. Incluye staging de salida que forma parte del workspace, no gastos del lenguaje anfitrión, stack, metadatos ni RSS. Para 6 y 9 se reserva también el workspace contractual de B, de forma conservadora. El tamaño consultado no certifica rendimiento ni convergencia.

### Funciones elementales

| context unary | nombre | regla tangente |
|---:|---|---|
|1|exp|exp(x)v|
|2|log|v/x, x>0|
|3|sqrt|v/(2 sqrt(x)), x>0|
|4|pow_int|p·x^(p−1)·v, p en [-1024,1024]; p=0 da 1 y tangente 0, incluso x=0; x=0 y p<0 rechazado|
|5|sin|cos(x)v|
|6|cos|−sin(x)v|
|7|tan|v/cos²(x), denominador computado no nulo|
|8|tanh|4 exp(−2abs(x))v/(1+exp(−2abs(x)))²|
|9|sigmoid|exp(−abs(x))v/(1+exp(−abs(x)))²|
|10|neg|−v|

Funciones binarias: 1 add, 2 sub, 3 mul, 4 div (denominador no nulo), 5 atan2(y,x) (rechaza origen y corte de fase y=0,x<0). El numerador de div/atan2 usa productos exactos, y el denominador usa magnitudes exactas. Para unary distintas de potencia, p=1. Los resultados no finitos se rechazan; el redondeo subnormal y el subdesbordamiento a cero son posibles. Las funciones exponencial, tanh y sigmoide usan escalamiento para conservar tangentes pequeñas aun si el valor se satura. Potencia entera y funciones de libm tienen precisión finita; no son un oráculo exacto de números reales. Puntos no diferenciables, activaciones neuronales por tramos y derivadas superiores requieren contratos adicionales de MLP/Opt.

## Uso C23

```c
int32_t r[6]={VMAR_AD_UNARY,1,1,1,VMAR_AD_SIN,2};
size_t z[5]; /* verificar estado */
vmar_na_ad_layout(r,z);
/* a={0.5,1,-2}; reservar out[z[2]] y workspace z[3], z[4] */
```

Ver ejemplo instalado [differential.c](../examples/differential.c) completo, con comprobación de estados.

## Uso Python y R

```python
from vmar_numalg import NumAlg
na=NumAlg(); ad=na.differential()
value,tangents=ad.unary('sin',[.5,1.],[[1,0],[0,1]])
X=ad.solve([[2,1],[1,3]],[[[1,0],[0,1]]],[[1],[2]],[[[0],[0]]])
F=ad.qr([[1,10],[2,3],[3,4]],diagnostics=True)
print(ad.layout('solve_dual',128,128,4))
```

```r
library(vmar.numalg)
motor <- na_abrir(); ad <- na_diferencial(motor)
ad$unary("sin", c(.5,1), diag(2))
ad$qr(matrix(c(1,10,2,3,3,4),3,byrow=TRUE), diagnostics=TRUE)
```

Las tangentes escalares son filas (k×m); los resultados de `ad.gemm`/`ad.solve` son lista de planos, valor primero. `binary('atan2',values,tangents,other,other_tangents)` interpreta el primer objeto como y, el segundo como x. Los consumidores 1.2.0 requieren el núcleo 1.2.0 para las operaciones nuevas; las operaciones originales pueden seguir utilizando FFI v1. Para una comparación explícita del producto estructurado con 1.1.0 usar `gemm_blocks`, no como fallback. Los ejemplos [Python](../examples/python/diferencial.py) y [R](../examples/R/diferencial.R) muestran todas las rutas representativas.

## Límites y responsabilidades

La incidencia `deficient9` se conserva; no se altera SVD/Schur. Opt posee AD inversa general y optimización; MLP las activaciones, retropropagación y los Jacobianos del regresor; vMAR/EQUDIF la integración temporal y variacional; GeoAlgSpa/CinEstArt las convenciones geométricas; ML/ADTR observación y evidencia. Las experiencias de Lorenz, integración implícita y Lyapunov de esta distribución son **casos sintéticos reproducibles**, no pruebas sobre datos hidrológicos de Piura. Se dispone de evidencia experimental Linux y de reproducción macOS/R 1.2.0 aportada por el investigador (08/12/2026). Véase [RESULTADOS_1_2_0.md](RESULTADOS_1_2_0.md). La evidencia de 1.1.0 no se presenta como nueva validación.
