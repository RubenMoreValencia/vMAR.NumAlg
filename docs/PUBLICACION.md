# Publicación de vMAR.NumAlg 1.3.0 — NA-H01–04

Repositorio existente: https://github.com/RubenMoreValencia/vMAR.NumAlg. La rama principal al preparar este cambio estaba en `f08330ea2ebb220c6b260ba9d641f6f96c79d461`. La aceptación macOS de 1.3.0 está registrada en `evidence/NA_H/acceptance_macos.md`. La actualización conserva la historia, agrega NA-H01–04, sus consumidores y la evidencia de validación. Se preservan los 52 símbolos previos y el pin histórico NumAlg 1.2.0 de DinDifMBody.

La publicación 1.3.0 se registra con el commit en `main`. La rueda Python 1.3.0 se encuentra en `distribution/python/`. El paquete R 1.3.0 se conserva como fuentes en `bindings/R/` y su validación `R CMD check: Status: OK` está anotada en el recibo de macOS. El tarball 1.2.0 permanece como artefacto histórico. No se afirma publicación en CRAN o PyPI.

## Reproducción de 1.3.0 en macOS

Desde la carpeta del repositorio, con Clang C23, CMake/CTest, R/Rscript, roxygen2, testthat, Python 3.10 o superior, NumPy y SciPy disponibles:

```sh
shasum -a 256 -c SHA256SUMS
source .venv/bin/activate
NA_COMPARE_SPECTRAL=1 NA_VALIDATE_R=1 CC=clang sh scripts/validar_1_3.sh
```

Los registros generados quedan en `build-evidence/`. La ejecución de aceptación suministrada pasó 18/18 CTest Release, 18/18 ASan/UBSan, 73/73 Python, las ocho operaciones NA-H en R y `R CMD check: Status: OK`. Los bancos de rendimiento local se omitieron por configuración. El banco histórico estructurado conserva dos `ERR_NO_CONVERGENCE` previstos.

## 1.2.0 — antecedente de publicación

El código de 1.2.0 fue publicado anteriormente en la rama `main` con commit `695af3e311f42e9b931d9541d01bc447bd61f5cf`. Su tag o página GitHub Release no formaron parte de aquella actualización. Esta nota histórica permanece para distinguir los registros previos de la publicación 1.3.0.


Repositorio existente: https://github.com/RubenMoreValencia/vMAR.NumAlg. Base oficial consultada: `17354ddd508e7dfa7843eb9b082df02ee26ec022`. No crear otro repositorio, no borrar `.git`, no usar push --force. El código 1.2.0 ya se encuentra en main (`695af3e311f42e9b931d9541d01bc447bd61f5cf`); la reproducción macOS/R superó los controles del 08/12/2026. El tarball validado está en `distribution/R/`. Los pasos siguientes se conservan como procedimiento reproducible y referencia histórica; no deben repetirse para una mera actualización documental.

## Reproducir en macOS / CLion / RStudio

Desde la carpeta extraída (no sobre una instalación antigua):

```sh
shasum -a 256 -c SHA256SUMS
source "$HOME/Downloads/NA-F1-B/.venv/bin/activate"
export MACOSX_DEPLOYMENT_TARGET=15.7
NA_COMPARE_SPECTRAL=1 NA_COMPARE_SCIPY=1 NA_VALIDATE_R=0 CC=clang sh scripts/validar_D.sh
sh scripts/validar_diferencial.sh
sh scripts/validar_R.sh
```

Requiere NumPy/SciPy en el entorno de contrastes, R y Rscript con roxygen2/testthat. El script R regenera documentación en copia temporal, exige Status: OK y 51 exportaciones, genera `build-evidence/vmar.numalg_1.2.0.tar.gz`. Guardar los registros nuevos; la validación histórica 1.1.0 no sustituye la nueva.

## Procedimiento histórico de actualización desde 1.1.0 (ya realizado)

```sh
git clone https://github.com/RubenMoreValencia/vMAR.NumAlg.git vMAR.NumAlg-repo
cd vMAR.NumAlg-repo
git status --short
git log -1 --oneline
# Ajustar ruta a la carpeta extraída ya validada:
ORIGEN="$HOME/Desktop/vMAR_Proyecto/NumAlg-1.2/vMAR.NumAlg"
rsync -av --dry-run --exclude='.git/' --exclude='build-evidence/' "$ORIGEN/" ./
rsync -av --exclude='.git/' --exclude='build-evidence/' "$ORIGEN/" ./
# Retirar únicamente el wheel sustituido, si está versionado:
if git ls-files --error-unmatch distribution/python/vmar_numalg-1.1.0-py3-none-any.whl >/dev/null 2>&1; then
 git rm distribution/python/vmar_numalg-1.1.0-py3-none-any.whl
fi
shasum -a 256 -c SHA256SUMS
git add .
git diff --cached --stat
git status --short
git commit -m "vMAR.NumAlg 1.2.0: native differential algebra NA-AD-01"
git push
git tag -a v1.2.0 -m "vMAR.NumAlg 1.2.0 NA-AD-01"
git push origin v1.2.0
```

Si el remoto cambió, revisar el diff antes de copiar. No borrar evidencias históricas ajenas a esta entrega. Crear Release v1.2.0 con RELEASE_NOTES.md; adjuntar el ZIP y wheel, y el tarball R únicamente tras ejecutar su validación. La preparación original no efectuó escritura remota; el investigador publicó posteriormente el código. A fecha de revisión 09/12/2026 no se encontraron GitHub Releases en la consulta de la colección de Releases; no se certificó la existencia de la etiqueta v1.2.0. Antes de crear una etiqueta, verificar `git tag -l v1.2.0` y `git ls-remote --tags origin refs/tags/v1.2.0`. No mover etiquetas existentes.
