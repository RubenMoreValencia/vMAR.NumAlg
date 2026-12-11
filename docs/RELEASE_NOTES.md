# vMAR.NumAlg 1.3.0 — NA-H01–04

Ampliación del motor C23 para sistemas dinámicos, control y estimación. Añade Schur real, exponencial matricial, Sylvester y Lyapunov continuas y discretas, CARE y DARE. Se agregan tres símbolos nativos. Los 52 símbolos de 1.2.0 permanecen disponibles. Los consumidores Python y R incluyen las ocho operaciones.

La validación macOS registró 18/18 CTest Release, 18/18 ASan/UBSan, 73/73 Python, `R CMD check: Status: OK`, las ocho operaciones NA-H en R y 186 comparaciones numéricas con 12 rechazos previstos. Se verificaron también los 230 valores FFI y 79 valores de composición. Las dos no convergencias históricas de `deficient9` permanecen declaradas. Los bancos de rendimiento locales se omitieron por configuración. Véanse el [contrato e informe](NA_H/Informe_1_3.md) y el [recibo de macOS](../evidence/NA_H/acceptance_macos.md).

NA-H05 permanece condicionado a la aparición de consumidores que lo requieran. La versión no incorpora una biblioteca de optimización ni un controlador. Autor: Rubén Alexander More Valencia. Licencia MIT.

---

# vMAR.NumAlg 1.2.0 — NA-AD-01

Ampliación funcional de álgebra estructurada y diferencial. Núcleo propio C23; mismo repositorio y contratos históricos. Diez nuevos identificadores operativos mediante una extensión de cinco símbolos públicos, 52 en total. Productos complejos, duales y escindidos directos; funciones elementales y propagación de múltiples tangentes; solve dual con una sola LU; QR sin pivoteo; consultas anticipadas de recursos. No hay duplicación del motor ni fallback.

Evidencia Linux: 17/17 Release y ASan/UBSan, 68/68 Python, 528/528 contrastes nuevos, 1084/1084 espectrales históricos, 230 valores C23–Python bit a bit. Los CSV originales de FFI y Hilbert son idénticos. Se mantienen dos no convergencias de `deficient9` (302/304). En el solve dual n=128 con cuatro RHS se observó 3,50× y 73,18% menos buffers contabilizados; n=8 mostró una regresión. Cota FFI 256 MiB preservada. No es una certificación de rendimiento universal. R/macOS 1.2.0 reproducidos según registros del investigador; Colab pendiente. El tarball R validado se encuentra en `distribution/R/`.

[Contrato](DIFERENCIAL_1_2.md) · [Resultados](RESULTADOS_1_2_0.md) · [Publicación](PUBLICACION.md). Autor: Rubén Alexander More Valencia. MIT.

**Reproducción macOS (08/12/2026, registros aportados por el investigador):** CTest Release y ASan/UBSan 17/17, 52 símbolos públicos, Python 68/68, NA12-E01–E06 528/528, espectral histórico 1.084/1.084, banco estructurado 302/304 (excepciones conocidas), `R CMD check: Status: OK`, 52 solicitudes/230 valores R–FFI bit a bit y cinco composiciones/79 valores. En solve dual n=128, p=4: 77,792 → 19,981 ms (3,89×); reducción de buffers contabilizados 73,18%. Colab, perfil mantisa64 y benchmarks históricos A/B/C no se han reproducido en esta validación de 1.2.0.
