# Actualizar vMAR.NumAlg a 1.1.0

Repositorio existente: https://github.com/RubenMoreValencia/vMAR.NumAlg. Base consultada: `4a700a68fadabcb2c2175aadd4485bcece4d7918`. No crear otro repositorio, no borrar `.git`, no usar push --force. La carpeta entregada contiene la distribución completa.

## Actualización segura

Verificar `shasum -a 256 -c SHA256SUMS` desde la carpeta extraída. Si se usa Linux, `sha256sum -c SHA256SUMS`. Clonar el repositorio existente en una carpeta aparte; comprobar que la rama esté limpia y que no hayan aparecido nuevos cambios que requieran reconciliación.

```sh
git clone https://github.com/RubenMoreValencia/vMAR.NumAlg.git vMAR.NumAlg-repo
cd vMAR.NumAlg-repo
git status --short
git log -1 --oneline
# Ajustar esta ruta a la carpeta extraída de la versión 1.1.0
ORIGEN="$HOME/Downloads/vMAR.NumAlg_1.1.0/vMAR.NumAlg"
# Vista previa. Excluir .git y no eliminar archivos ajenos.
rsync -av --dry-run --exclude='.git/' "$ORIGEN/" ./
rsync -av --exclude='.git/' "$ORIGEN/" ./
# Retirar solamente el wheel anterior si está rastreado y ya no se necesita.
git ls-files distribution/python/
# git rm distribution/python/vmar_numalg-1.0.0-py3-none-any.whl
shasum -a 256 -c SHA256SUMS
git add .
git diff --cached --stat
git status --short
git commit -m "vMAR.NumAlg 1.1.0: structured algebra NA-CX-01"
git push
git tag -a v1.1.0 -m "vMAR.NumAlg 1.1.0 — NA-CX-01"
git push origin v1.1.0
```

Si el remoto ha cambiado desde la base consultada, revisar el diff antes de copiar. No eliminar archivos históricos ajenos a esta entrega. Crear la Release `v1.1.0` usando RELEASE_NOTES.md y adjuntar el ZIP/wheel. El tarball R solo se adjunta tras su construcción y comprobación local. No se ha efectuado ninguna escritura remota durante el empaquetado.
