# vMAR.NumAlg 1.2.0 | Presentación científica

**Un fundamento algebraico propio para la expansión matemática del ecosistema vMAR**

Dr. Rubén Alexander More Valencia · Filosofía DSNeuralRNAS · Universidad Nacional de Piura

## Ampliación funcional 1.2.0

**Álgebra diferencial y escalabilidad estructural:** NumAlg opera sobre valores y tangentes con el mismo motor matemático. Las seis mejoras MF01–MF06 incorporan productos estructurados sin duplicar bloques, primitivas duales, direcciones agrupadas, resolución diferenciable mediante LU reutilizada, QR sin pivoteo y recursos consultables. La finalidad es facilitar Jacobianos de modelos compactos, análisis variacional, integración y optimización en los motores especializados, sin duplicarlos. La evidencia de NA-AD-01 incluye 528/528 nuevos contrastes y aceleración observada de 3,50× en el solve dual de dimensión 128/p=4, con reducción de buffers contabilizados de 73,18%. En macOS se reprodujeron 528/528 contrastes, 17/17 suites Release y sanitizadores y 68/68 pruebas Python; R CMD check: Status: OK. Solve dual n=128, p=4: 3,89× en macOS. Colab no ejecutado. Véanse [contrato](DIFERENCIAL_1_2.md) y [resultados](RESULTADOS_1_2_0.md). La exposición siguiente conserva los fundamentos históricos de 1.0.0 y 1.1.0.

## Problema y propósito

Los motores que estudian sistemas dinámicos, aprendizaje y configuraciones geométricas necesitan operaciones algebraicas generalizables. Reimplementar esas operaciones en cada biblioteca aumenta la duplicación, dificulta la interpretación de las fronteras numéricas y fragmenta la evidencia. NumAlg separa la responsabilidad matemática común de las aplicaciones que la utilizan.

## Qué se logró

- 44 operaciones nativas C23 en álgebra, resolución lineal y álgebra espectral, con contratos de dimensiones, memoria, errores, precisión y diagnóstico.
- Tres infraestructuras aritméticas complementarias: acumulación diádica exacta, división de magnitudes exactas y mantisa/exponente separados.
- Interfaces funcionales C23, R y Python que invocan el mismo motor. El protocolo FFI preserva la información mediante un contrato plano versionado.
- Optimización del producto temporal del acumulador, preservando la capacidad de 134 bloques. Aceleraciones observadas de hasta 5.09× frente a D-HF2 en el banco estudiado.
- Evidencia matemática independiente, pruebas de memoria, consumidores instalados y experimentos de composición.

## Tres ejemplos que explican su contribución

| Situación | Resultado o capacidad recuperada |
|---|---|
| Cancelación de magnitudes: 10^16 + 1 - 10^16 | Producto interno exacto = 1. |
| Sistema triangular con numerador intermedio 2 × DBL_MAX | Cociente final representable = 2. |
| Regularización con sigma = lambda = b = 2^-1074 | Resultado = 0.5, evitando materializar cuadrados subnormales perdidos. |

La validación de un residuo subnormal muestra otra diferencia relevante: aunque el residuo se redondee a cero, el error hacia atrás puede ser uno. NumAlg conserva la información del numerador y denominador en ese diagnóstico.

## Composición científica

```mermaid
flowchart LR
  EQ[EQUDIF: trayectoria RK4] --> N[NumAlg: Vandermonde y producto interno]
  VM[vMAR: curvatura] --> H[NumAlg: descomposición espectral]
  N --> D[Derivada recuperada]
  H --> C[Direcciones y curvatura]
  S[Jacobiano redundante] --> P[NumAlg: SVD, pseudoinversa, espacio nulo]
  P --> J[Solución de norma mínima]
```

Los experimentos E01–E05 corresponden a integración diferencial, Hessiana, Hilbert, Jacobiano y regularización. Los dos primeros consumen fuentes fijadas de motores propios. En Linux se verificaron 79 valores C23–Python; D-HF2 obtuvo también los 79 en R. La composición no modifica los motores originales ni certifica un sistema de control físico.

## Desempeño y evidencia

La comparación pareada Linux 1.0.0 frente a D-HF2 muestra 3.35× en GEMM 128×128, 4.47× en QRCP 64×32 y 1.54× en SVD 32×32. Los resultados incluyen casos sin aceleración, como LU 32×32. Las 16 suites nativas y los controles adicionales del acumulador, 1084 contrastes espectrales y 52 pruebas del consumidor Python fueron satisfactorios. Las condiciones y CSV completos se encuentran en [RESULTADOS_1_0_0.md](RESULTADOS_1_0_0.md).

## Alcance y evolución

NumAlg no sustituye a los motores dinámicos o neuronales ni implementa toda la geometría o cinemática. Les proporciona fundamentos matemáticos para construir nuevas capacidades. La siguiente expansión prevista es vMAR.GeoAlgSpa; la futura cinemática puede aprovechar pseudoinversas y espacios nulos. Los experimentos y mejoras posteriores se incorporarán mediante versiones, sin reabrir los hitos validados. El núcleo optimizado se reprodujo en macOS durante NA-CX-01; los registros aportados incluyen R CMD check: Status: OK. No se declara superioridad general sobre bibliotecas numéricas externas.

[Inicio](../README.md) · [Catálogo y ejemplos](API.md) · [Evidencia](../evidence/Final_linux/)

## Ampliación 1.1.0: estructuras algebraicas

El mismo motor real opera sobre complejos, duales y escindidos mediante pares y bloques reales. Los complejos admiten coordenadas polares escalares. El producto dual (3+ε)^2=9+6ε ilustra el transporte de tangentes para Opt. Los productos complejos y la fase son reutilizables para Signal y CtrlMov. No se implementa todavía Schur general ni SVD compleja explícita. El banco estructurado obtuvo 302/304; dos solicitudes de una misma matriz deficiente no convergieron. [Contrato y ejemplos](ESTRUCTURAS_1_1.md) · [Resultados](RESULTADOS_1_1_0.md).
