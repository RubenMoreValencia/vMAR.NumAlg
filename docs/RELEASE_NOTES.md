# vMAR.NumAlg 1.0.0

Primera distribución operacional del motor de álgebra numérica científica de la Filosofía DSNeuralRNAS, con 44 operaciones matemáticas C23 y FFI v1.0.0 (47 símbolos públicos).

- Álgebra exacta de reducciones especificadas, LU, QRCP, Cholesky, refinamiento, autovalores simétricos, SVD económica, pseudoinversa, subespacios y Tikhonov.
- Optimización del acumulador exacto con producto temporal disperso: hasta 5.09× en los casos medidos frente a la línea base D-HF2 (sin superioridad general ni aceleración universal).
- Consumidores R y Python del mismo motor; ejemplos completos y experimentos de composición EQUDIF–NumAlg y vMAR–NumAlg.
- Linux: 16/16 CTest Release, 16/16 sanitizadores, 16/16 mantisa binary64; 262144 transiciones, 4096 redondeos, 2521 raíces comparadas con el acumulador histórico. 1084 contrastes espectrales y 52 pruebas Python. 230 valores diferenciales y 79 de composición idénticos.

**Estado de plataformas:** la versión previa D-HF2 superó macOS y R CMD check sin advertencias. La versión optimizada 1.0.0 se ha validado en Linux C23/Python; la reproducción de 1.0.0 en macOS/R aún no está registrada. Las pruebas de grandes dimensiones, coste sistemático de FFI y portabilidad física ARM se mantienen como investigación futura.

Distribución fuente con wheel Python (requiere biblioteca nativa), paquete R fuente, evidencias y licencias. Sin dependencia de BLAS/LAPACK para el motor. Autor: Rubén Alexander More Valencia. Licencia MIT.
