# vmar.numalg 1.3.0

La versión 1.3.0 incorpora na_dinamica para schur, expm, sylc, syld, lyapc, lyapd, care y dare. Las ocho operaciones pasaron el contraste en R y el paquete obtuvo R CMD check Status: OK. Véase reference/H/contraste.R y evidence/NA_H/acceptance_macos.md.

Paquete consumidor R del motor C23 instalado. R >= 4.2. Configure `VMAR_NUMALG_LIBRARY_PATH` con la ruta absoluta de la biblioteca compartida. `na_abrir()` valida FFI v1.0.0; las operaciones NA-AD-01 y NA-H requieren el motor nativo 1.3.0. No duplica algoritmos ni necesita compilar código propio del paquete. Los factores y diagnósticos son listas; matrices empaquetadas por filas y permutaciones de alto nivel base uno. No descargar la biblioteca compartida mientras existan objetos de motor.

Desde la raíz del repositorio, después de instalar el motor y configurar su ruta:

```sh
R CMD INSTALL bindings/R
```

```r
library(vmar.numalg)
motor <- na_abrir()
na_dot(motor, c(1e16, 1, -1e16), rep(1, 3))
na_solve(motor, matrix(c(4, 1, 1, 3), 2, byrow = TRUE), c(7, -1))
ad <- na_diferencial(motor)
ad$unary("sin", c(.5, 1), diag(2))
ad$qr(matrix(c(1,10,2,3,3,4), 3, byrow=TRUE), diagnostics=TRUE)
ctx <- na_estructurada(motor, "dual")
```

NA-CX-01: complejos, duales y escindidos. NA-AD-01: primitivas diferenciales nativas, múltiples tangentes, productos estructurados directos, solve dual con LU reutilizada, QR sin pivoteo y consulta de recursos. Consultar [README principal](../../README.md), [contrato diferencial](../../docs/DIFERENCIAL_1_2.md) y [ejemplos R](../../examples/R/diferencial.R).

Para regenerar formalmente NAMESPACE y Rd, instalar y validar, ejecutar `scripts/validar_D.sh` y `scripts/validar_R.sh` desde la raíz. El 08/12/2026 el investigador reprodujo en macOS `R CMD check: Status: OK`, 52 solicitudes/230 valores R–FFI bit a bit y cinco composiciones/79 valores. El tarball publicado es el resultado de esa ejecución; su README interno conserva el texto de la preparación original. Esta actualización documental no reconstruye el tarball ni modifica el motor. Colab no ejecutado. Autor: Rubén Alexander More Valencia. Licencia MIT.
