# Registro histórico de validación macOS / R — MP-F2-D-HF2

**Procedencia:** resultados de Terminal de CLion y RStudio reportados por el investigador en la conversación de desarrollo. Esta es una síntesis de esos registros, no una copia de los archivos LOG originales ni una nueva ejecución de NumAlg 1.0.0.

| Control | Resultado reportado |
|---|---|
| CTest Release y ASan/UBSan | 15/15 en cada configuración |
| Comprobaciones A–B–C–D | 2348/2348 |
| Símbolos nativos + FFI | 47/47 |
| Contrastes espectrales | 88 históricos + 996 adicionales |
| Oráculos independientes R–C23 A/B/C | 10 + 15 + 13 = 38 casos |
| Python instalado | 52 pruebas OK; 52 solicitudes y 230 valores bit a bit |
| Composición Python–C23 | 5/5, 79 valores |
| HF1 | Regeneración documental roxygen2 8.1.1 y NAMESPACE |
| HF2 | Corrección Unicode de cinco cadenas, preservando mensajes |
| R CMD check posterior a HF2 | Status: OK |
| R–FFI | 52 casos; 230 valores bit a bit; 44 operaciones |
| Composición R–C23 | 5/5 experiencias; 79 valores bit a bit |
| Script R final | Código de salida 0 |

Fragmento final reportado:

```text
* checking tests ... OK
  Running ‘testthat.R’
* DONE
Status: OK
PASS R-FFI: 52 casos; 230 valores bit a bit; 44 operaciones
PASS composicion R-C23: 5/5 experiencias; 79 valores bit a bit
Código de salida: 0
```

El paquete construido en aquel entorno fue `vmar.numalg_0.4.0.9000.tar.gz`. El paquete fuente de esta distribución se identifica como 1.0.0, preserva las correcciones HF1/HF2 y debe generar su propio tarball y registros al reproducirse. No se incluye el tarball anterior como si fuera 1.0.0.
