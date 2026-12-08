# vmar.numalg 1.1.0

Paquete consumidor R del motor C23 instalado. Configure `VMAR_NUMALG_LIBRARY_PATH` con la ruta absoluta de la biblioteca compartida; `na_abrir()` valida FFI v1.0.0. No duplica algoritmos ni requiere compilación propia del paquete. R >= 4.2. Los factores y diagnósticos son listas; las matrices R se empaquetan por filas y las permutaciones de alto nivel usan base uno. No descargar el DLL mientras existan objetos de motor.

```r
library(vmar.numalg)
motor <- na_abrir()
na_dot(motor, c(1e16, 1, -1e16), rep(1, 3))
na_solve(motor, matrix(c(4, 1, 1, 3), 2, byrow = TRUE), c(7, -1))
```

Instalar el motor C23 primero. Para regenerar formalmente NAMESPACE y Rd, construir, instalar y validar, ejecutar `scripts/validar_D.sh` y luego `scripts/validar_R.sh` desde la raíz del proyecto. Ver README principal. Los Rd incluidos son candidatos derivados de las etiquetas roxygen. D-HF2 superó `R CMD check: Status: OK`, 52 solicitudes/230 valores diferenciales y 5 composiciones/79 valores; no se ha ejecutado R CMD check de la versión optimizada 1.0.0 en Linux por falta de Rscript. Los parches documentales y Unicode están incorporados. Autor: Rubén Alexander More Valencia. Licencia MIT.

NA-CX-01: adaptador estructurado sobre el motor nativo 1.0.0 inalterado. Véase docs/ESTRUCTURAS_1_1.md de la raíz. La candidatura NA-CX-01 superó R CMD check en macOS según el registro del investigador; la nueva versión de metadatos 1.1.0 no se ha ejecutado en R aquí.
