# MP-F2-B — Recuperación y procedencia matemática

**Fecha de control:** 2026-12-07. Investigador: Rubén Alexander More Valencia. Filosofía DSNeuralRNAS.

## Línea base

Se verificaron 68/68 huellas del ZIP MP-F2-A, se aplicó el parche HF1 original y se verificaron 68/68 huellas del resultado. La reconstrucción no es una lectura de la copia privada del Mac: es la misma distribución entregada más el parche ratificado. `src/numalg.c` conserva la huella HF1 `4bab7a8dd450255ffb88ed971e3f96eb6623c7c418eed2f9b2aef5e7c1f691b6`; `src/exact.c` conserva `092683f8fa130e58179fde5a3be2e7b9490d236c0216f5cca689eaf6595101a8`. Se verificaron también las 75 huellas del paquete MP-F1-Final y las 13 de NA-F1-B; `reference/B` preserva el bloque B histórico completo. Se conservan los 20 símbolos de A y se añaden los 15 de B de la especificación consolidada. No se declara ABI estable.

MP-RG-001: se consultaron los ocho HEAD y README oficiales de RubenMoreValencia; commits y blobs iguales a la línea base A. Véase `repositorios_B.csv`. No se modificó repositorio remoto ni se adoptó una actualización automática. La comparación de revisión y README no sustituye una auditoría exhaustiva de todos los archivos remotos.

## Antecedentes matemáticos recuperados

* `EQUDIF.DSNeuralRNAS_0.2.0.27_F20L33_HF1.zip`, SHA-256 `e4279f6b5d8cd2103b0679130a8ef6a84ed91b88811a9e69bc0d8763583a74ae`: `EQUDIF.DSNeuralRNAS/R/95_f20l33_sin_solucion_exacta.R`, líneas 33–41. Construcción de stencil polinómico de cinco puntos, offsets locales; línea 39 `vandermonde <- t(vapply(0:4,function(k) offsets^k,numeric(5L)))`; línea 40 `weights <- as.numeric(solve(vandermonde,c(0,1,0,0,0)))/h`; línea 41 acumulación de pesos. El test nativo V01 y el consumidor B11 recuperan el caso centrado, pesos `(1,-8,0,8,-1)/12`; no implementan ni sustituyen toda la rutina EQUDIF.
* `ProyectosR_FilosfiaDSNeuralRNAS.zip`, SHA-256 `71354b09e44531bd3bb38c683a2af74f9c199c4c196d1e1981bb4eb53d6b25ac`: `DSNeuralRNAS/R/geometria_aprendizaje.R`, línea 210, `eigen(H, symmetric = TRUE, only.values = TRUE)`. Antecedente de C, no se atribuye a B una implementación espectral.
* `vMAR_Proyecto.zip`, SHA-256 `61acb45f3fe09b65bbd093c3ea4e05e46d6175c308e3942bd24a88d020f8f50d`: la recuperación anterior MP-F0 identificó operaciones algebraicas especializadas; esta fase no pretende una búsqueda exhaustiva adicional de LU/QR/Cholesky en todos los motores. La independencia de NumAlg se mantiene por decisión arquitectónica ratificada.

## Pendientes de procedencia

Conservar el registro MP-F0 de fuentes independientes Core, FormalSpec, ObservableLearning y fuentes completas de determinadas revisiones Image/Prototypes. El motor B no depende de ellas; no se interpreta este hito como cierre de esos pendientes. La licencia MIT de NumAlg sigue siendo candidata hasta su ratificación de publicación. Referencias bibliográficas y decisiones de MP-F1 se conservan en `reference/B/ESPECIFICACION_B.md` y `docs/D04_PERFILES_Y_ALGORITMOS.md`. Los métodos clásicos LU/QR/Cholesky no se reivindican como invención.
