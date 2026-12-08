# Evidencia de NA-CX-01 — versión 1.1.0

Base publicada: `4a700a68fadabcb2c2175aadd4485bcece4d7918`. Se conserva la implementación C23 de 1.0.0, FFI 1.0.0 y sus 47 símbolos. La ampliación se realiza en los consumidores.

| Control | Linux candidato | macOS candidato (registro aportado por el autor) |
|---|---|---|
| CTest Release | 16/16 | 16/16 |
| ASan/UBSan | Evidencia previa 1.0.0 | 16/16 |
| Python instalado | 60/60 | 60/60 |
| Productos Fraction | 120/120; 2160 componentes | 120/120; 2160 componentes |
| Banco estructurado | 302/304 | 302/304 |
| R CMD check | No disponible | Status: OK |
| R-FFI histórico | No disponible | 52 casos, 230 valores |
| Composición R-C23 | No disponible | 5/5, 79 valores |

El registro macOS se recibió en la conversación; no se dispone de los archivos locales originales del investigador. La ejecución no incluyó el perfil mantisa64, los 1084 contrastes espectrales históricos ni los benchmarks ampliados. Sus registros anteriores siguen siendo históricos.

**Limitación reproducida:** deficient9, matriz compleja 3×4 de rango uno: dos solicitudes (rango y pseudoinversa) devuelven ERR_NO_CONVERGENCE, incluso con 500 barridos y tolerancia 1e-12. Los resultados se conservan en `evidence/NA_CX_linux/structured.csv`; no se emplea fallback ni se contabilizan como aprobados. No se ofrecen garantías universales de convergencia.

La versión de distribución 1.1.0 actualiza metadatos, documentación y scripts, sin modificar los algoritmos ratificados. El tarball R 1.1.0 debe generarse localmente con `scripts/validar_R.sh`; el candidato 1.1.0.9000 ya superó el control macOS.

## Reutilización contextual — MP-RG-003

Identificar capacidades existentes, seleccionar representaciones que preserven las propiedades requeridas y ampliar únicamente las operaciones faltantes mediante versionado compatible. Skills consumidores seleccionan y componen operaciones; no duplican motores. GeoAlgSpa conserva geometría, Opt diferenciación automática, Signal Fourier/FFT.

## Comprobación nueva del paquete final 1.1.0 en Linux

Desde una carpeta extraída de la candidatura se construyó el motor, se instaló en un prefijo separado y se instaló el wheel 1.1.0 en un directorio Python independiente. Se comprobó la coincidencia de `__version__` y los metadatos del wheel. Resultado: Release 16/16, símbolos 47/47, Python 60/60, 44 operaciones del ejemplo histórico ejecutadas, ejemplo estructurado C23 3/3, 52 casos/230 valores diferenciales, banco 302/304 con los mismos dos fallos. Ver `evidence/publicacion_1_1/`. Los 21 archivos de `src/` e `include/` son idénticos a los del ZIP 1.0.0. Los adaptadores estructurados y la prueba R específica son idénticos a los de la candidatura. R/Rscript no está disponible en el entorno de empaquetado; no se declara una nueva ejecución R del tarball 1.1.0.
