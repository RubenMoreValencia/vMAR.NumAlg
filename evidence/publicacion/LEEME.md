# Comprobaciones del empaquetado 1.0.0

Ejecución nueva en Linux, desde una copia limpia de la carpeta de publicación. Se reconstruyó la biblioteca compartida en un directorio temporal externo, se instaló por CMake y se compiló un consumidor independiente. El wheel se reconstruyó únicamente para actualizar sus metadatos documentales; se instaló en un directorio privado y se ejecutaron las pruebas sobre el paquete instalado. No se modificaron el motor ni los encabezados ni las envolturas: 28/28 archivos comparados byte por byte con el árbol optimizado de MP-F2-Final.

| Control | Resultado / registro |
|---|---|
| Release CTest | 16/16 — `ctest_release.log` |
| Ejemplo nativo | dot=1, x=(2,-1), eta_inf=0 — `ejemplo_C23.log` |
| Ejemplo completo Python | 44/44 — `ejemplo_Python.log` |
| Python unittest | 52/52 — `Python_tests.log` |
| Transporte C23–Python | 52/52 solicitudes, 230 valores bit a bit — `ffi_python.log` |
| Símbolos | 47/47 — `simbolos.log` |
| Reproducción del comparador de benchmarks | 57 filas pareadas a partir de los CSV originales, sin medir de nuevo — `benchmark_comparador.log` |
| Procedencia de motores fijados | 10/10 archivos |

La salida CSV del consumidor FFI directo se comparó byte a byte con el CSV de MP-F2-Final y coincidió. Los registros previos de ASan/UBSan, mantisa binary64, contraste espectral y composición están en `../Final_linux/`; no se ejecutaron otra vez durante el empaquetado. El ejemplo R y el `R CMD check` de 1.0.0 requieren R/Rscript, no disponibles en este entorno. Los resultados D-HF2 en macOS/R corresponden a la ejecución previa reportada por el investigador. El cuaderno Colab está preparado, no ejecutado en Colab. No se creó ni modificó un repositorio remoto.
