# vMAR.NumAlg 1.1.0 — NA-CX-01

Ampliación funcional del mismo motor de álgebra numérica científica: números y matrices complejos, duales y escindidos; coordenadas polares complejas escalares. R y Python reutilizan la API real C23 existente mediante representaciones por componentes y bloques, conservando 44 operaciones nativas, 47 símbolos y FFI v1.0.0. No se incorpora otro motor.

- Aritmética estructurada, productos exactos por componente, resolución de sistemas invertibles.
- Complejos: producto hermítico, adjunto, norma, rango, pseudoinversa, mínimos cuadrados, Tikhonov y valores propios hermíticos conforme al contrato.
- Evidencias de la candidatura: Linux y macOS 60/60 Python y 302/304 solicitudes estructuradas; macOS 16/16 Release y ASan/UBSan, R CMD check Status: OK.
- Limitación conocida: deficient9 devuelve ERR_NO_CONVERGENCE en rango y pseudoinversa. No hay fallback ni soporte de Schur general, SVD compleja explícita o autodiferenciación general.

La distribución 1.1.0 conserva el núcleo publicado 1.0.0. El wheel Python requiere instalar la biblioteca nativa. El paquete R fuente incluye documentación y pruebas; generar el tarball con el procedimiento formal local. [Resultados](RESULTADOS_1_1_0.md) · [Contratos](ESTRUCTURAS_1_1.md). Autor: Rubén Alexander More Valencia. MIT.
