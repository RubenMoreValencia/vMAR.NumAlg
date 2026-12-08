# Actualizar vMAR.NumAlg a 1.2.0

Repositorio existente: https://github.com/RubenMoreValencia/vMAR.NumAlg. Base oficial consultada: `17354ddd508e7dfa7843eb9b082df02ee26ec022`. No crear otro repositorio, no borrar `.git`, no usar push --force. La carpeta entregada contiene el código, wheel, documentación y evidencia Linux; reproducir en macOS y R antes de etiquetar la publicación definitiva.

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

## Actualizar el repositorio conservando su historial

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

Si el remoto cambió, revisar el diff antes de copiar. No borrar evidencias históricas ajenas a esta entrega. Crear Release v1.2.0 con RELEASE_NOTES.md; adjuntar el ZIP y wheel, y el tarball R únicamente tras ejecutar su validación. No se efectuó escritura remota durante esta entrega.
