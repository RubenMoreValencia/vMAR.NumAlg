# NumAlg 1.1.0 — Álgebra estructurada (NA-CX-01)

**Documento histórico:** para 1.2.0, las rutas nativas, división escalar, múltiples tangentes y resolución dual reutilizando LU se describen en [DIFERENCIAL_1_2.md](DIFERENCIAL_1_2.md). Las afirmaciones sobre ausencia de nuevos símbolos y rutas por bloques corresponden a 1.1.0.

Extensión compatible por composición sobre vMAR.NumAlg 1.0.0, commit publicado `4a700a68fadabcb2c2175aadd4485bcece4d7918`. No se modifica el núcleo C23 ni la FFI v1.0.0. Distribución Python/R/CMake 1.1.0; los archivos del motor y la FFI conservan el contenido de 1.0.0. La publicación remota de 1.1.0 corresponde al autor.

## Contrato

Representamos A=B+jC con B,C matrices reales finitas de iguales dimensiones positivas, j²=s, s∈{-1,0,1}. Dominio explícito `complex`, `dual`, `split`. No hay conversión automática entre dominios. Phi_s(A)=[[B,sC],[C,B]] preserva suma y producto en aritmética exacta. La acción sobre un RHS usa el apilamiento [D;E]. Los resultados son pares, no factores reales reinterpretados como complejos. Python conserva pares inmutables. R vuelve a verificar sus listas al consumirlas. El transporte real sigue usando layout, límites y errores FFI v1; se consulta layout antes de materializar bloques en GEMM, LU y SVD. Las copias en el anfitrión no forman parte de la cota FFI de 256 MiB.

| Capacidad | Complex | Dual | Split |
|---|---|---|---|
| Pares, suma, resta, conjugación, GEMM | sí | sí | sí |
| Resolución cuadrada por LU real | si invertible | si parte real invertible | si B+C y B-C invertibles |
| Producto hermítico, adjunto, norma Frobenius | sí | no | no |
| Polar escalar (radio>=0, fase radianes) | sí | no | no |
| Rango, pseudoinversa, mínimos cuadrados, Tikhonov | sí, condicionados a éxito SVD | no | no |
| Valores propios hermíticos | sí, por parejas | no | no |

GEMM realiza una reducción exacta por componente de salida con el núcleo real, no suma dos GEMM redondeados. Dot hermítico usa dos reducciones exactas. Polar usa cos/sin/atan2 de la biblioteca matemática del anfitrión, y escala/norma de NumAlg; no promete trigonometría correctamente redondeada. Fase principal (-pi,pi], cero representado como (0,0). No es descomposición polar matricial. La conjugación de dual/split es la involución j→-j, no equivale a transpuesta real en esos dominios. No se atribuye norma positiva de cuerpo a dual/split. Divisores de cero y fallos numéricos se propagan; no existe solver alternativo.

Para SVD compleja se usan los factores reales, no se devuelven U,V complejos. Rango: se aplica la política nativa sobre valores singulares ordenados; rango real impar significa pareja cortada y produce error. Pares retenidos deben satisfacer separación relativa <=pair_rtol (candidato 1e-10). No se fuerza igualdad de valores singulares ni se redondea rango. Pares descartados se conservan como información. Pseudoinversa se calcula resolviendo para identidad compleja; corresponde al modelo retenido. Los indicadores `quality_real` pertenecen a la factorización real. `eigh_values` exige estructura hermítica exacta, comprueba las parejas con escala espectral global y devuelve sus promedios mediante dot exacto; no recupera autovectores ni certifica precisión relativa de valores próximos a cero. Tikhonov usa todas las singularidades y lambda positiva, no aplica truncamiento implícito.

## Uso

```python
from vmar_numalg import NumAlg
na=NumAlg(); cx=na.structured('complex')
A=cx.cartesian([[1+1j,0],[0,2-1j]])
b=cx.cartesian([[3+1j],[1+3j]])
print(cx.solve(A,b).as_complex())
print(cx.to_polar(cx.from_polar(5,0.9272952180016122)))
d=na.structured('dual'); x=d.pair([[3]],[[1]])
print(d.gemm(x,x)) # (9,6) -> 9+6 epsilon
```

R: `ctx <- na_estructurada(na_abrir(), "complex")`, seguido de `ctx$cartesian(A)`, `ctx$solve(A,b)`, `ctx$as_complex(x)`. Véanse ejemplos completos en `examples/R/estructuras.R`. C23: `examples/structured.c` construye bloques explícitos y llama a la API real. No hay nuevos símbolos C ni identificadores FFI.

## Evidencia y límites

Linux, biblioteca instalada: 16/16 CTest históricos Release; 60/60 unittest del wheel (52 históricos + 8 nuevos métodos de prueba); 3/3 contextos C23. Banco independiente: 304 solicitudes, 302 correctas; 184 comparaciones solicitadas NumPy (182 correctas), 120 casos Fraction con 2160 componentes exactas (comparación de valores binary64, no de signo de cero). Un caso de rango deficiente (3×4 complejo, rango 1) produjo ERR_NO_CONVERGENCE tanto para rango como pseudoinversa. No se resolvió con 500 barridos, ni con tolerancia de rotación 1e-12 y 500 barridos. Los dos fallos quedan en el CSV, no se convierten en PASS. El perfil ordinario sigue siendo 8*2^-53,100 barridos. Esto motiva una futura mejora de SVD para deficiencia de rango; no obliga a reabrir 1.0.0. El investigador reprodujo NA-CX-01 en macOS: Release y ASan/UBSan 16/16, Python 60/60, banco 302/304 y R CMD check Status: OK. Se conserva la distinción entre esa ejecución de la candidatura y el empaquetado 1.1.0. Véase RESULTADOS_1_1_0.md. No hay espectro general no hermítico, Schur, SVD compleja explícita, polar matricial, cuaterniones ni autodiferenciación general.

## Encaje contextual

NumAlg posee las representaciones algebraicas de uso transversal. GeoAlgSpa conserva SO/SE, cuaterniones y geometría; Opt la diferenciación automática; Signal Fourier/FFT; Ctrl polos/respuesta frecuencial; EQUDIF la dinámica; ADTR evidencia. Los números duales pueden transportar un valor y una tangente de expresiones algebraicas, no sustituyen la infraestructura de diferenciación. El dominio split queda como experiencia contextual; no es un modelo físico de relatividad. No crear otro motor ni nuevas dependencias obligatorias. Un skill debe identificar el dominio y la operación, consumir el adaptador y registrar estado y parámetros; si falta una operación, no inventar un resultado. MP-RG-002: evolución por versión, sin reabrir hitos ya aprobados.
