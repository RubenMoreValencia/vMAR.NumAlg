# Publicar la carpeta vMAR.NumAlg 1.0.0

El contenido de la carpeta `vMAR.NumAlg` es la raíz del repositorio; no subir el ZIP como único archivo. La distribución contiene fuentes, contratos, ejemplos, wheel Python y evidencias selladas. No contiene builds Linux, cachés ni rutas CMake locales. La licencia MIT existente y los avisos de las fuentes fijadas se conservan.

## 1. Comprobar la entrega

```sh
cd /ruta/a/vMAR.NumAlg
shasum -a 256 -c SHA256SUMS # macOS
```

En Linux usar `sha256sum -c SHA256SUMS`. No confundir SHA del ZIP con el manifiesto de archivos internos. Las comprobaciones macOS/R de la versión optimizada pueden ejecutarse con los scripts del README; su estado permanece explícito hasta disponer de registros.

## 2. Publicar el repositorio

Crear en GitHub, desde la cuenta del investigador, un repositorio vacío llamado `vMAR.NumAlg` (elegir visibilidad y no inicializar README, licencia ni .gitignore, pues ya se incluyen). La última consulta del repositorio `RubenMoreValencia/vMAR.NumAlg` devolvió 404, lo que significa que no fue accesible al conector, no que se haya demostrado su inexistencia. Si el repositorio ya existe y contiene commits, clonarlo y reconciliar su contenido antes de subir; no usar `--force`.

Para un repositorio nuevo vacío, desde la carpeta entregada:

```sh
git init -b main
git add .
git status --short
git commit -m "vMAR.NumAlg 1.0.0: numerical algebra and exact accumulator optimization"
git remote add origin https://github.com/RubenMoreValencia/vMAR.NumAlg.git
git push -u origin main
git tag -a v1.0.0 -m "vMAR.NumAlg 1.0.0"
git push origin v1.0.0
```

El inicio de sesión/autenticación Git corresponde al autor. Si se prefiere usar GitHub Desktop o la interfaz web, preservar la estructura de subdirectorios. El conector no creó repositorio ni publicó archivos durante la preparación de esta carpeta.

## 3. Release GitHub

En el repositorio: Releases → Draft a new release → elegir `v1.0.0`, título `vMAR.NumAlg 1.0.0`, copiar las notas de `RELEASE_NOTES.md`. Adjuntar opcionalmente el ZIP completo y el wheel `distribution/python/vmar_numalg-1.0.0-py3-none-any.whl`. El wheel requiere el motor compilado/instalado aparte. Adjuntar el tarball R 1.0.0 únicamente después de generarlo mediante el procedimiento R y comprobar sus registros.

Descripción corta sugerida: `Native C23 numerical algebra engine for DSNeuralRNAS/vMAR, with R and Python interfaces, exact reductions and scientific validation.`

Topics sugeridos: `numerical-algebra`, `c23`, `linear-algebra`, `scientific-computing`, `r`, `python`, `svd`, `numerical-methods`, `dsneuralrnas`, `vmar`.

## 4. Versionado evolutivo

MP-RG-002: una versión publicada es una línea base operacional. Correcciones compatibles 1.0.x; optimizaciones y ampliaciones compatibles 1.x.0; cambios incompatibles 2.0.0. No generar nuevas consolidaciones obligatorias para reabrir lo ya validado. Mantener los contratos públicos, evidencias y notas de cambios de cada versión. MP-RG-001: consultar las revisiones oficiales antes de nuevas ampliaciones. No modificar otros motores automáticamente.
