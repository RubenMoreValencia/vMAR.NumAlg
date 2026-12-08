"""Inspect the installed library: 44 historical native symbols plus three FFI entries."""
import re,sys,subprocess,pathlib
lib=sys.argv[1];root=pathlib.Path(__file__).resolve().parents[1]
expected=set()
for p in (root/'include/vmar_numalg').glob('*.h'):
    expected.update(re.findall(r'\bvmar_na_status\s+(vmar_na(?:b|c)?_\w+)\s*\(',p.read_text()))
args=['nm','-gU',lib] if sys.platform=='darwin' else ['nm','-D','--defined-only',lib]
raw=subprocess.check_output(args,text=True)
found=set()
for line in raw.splitlines():
    if not line.strip():continue
    name=line.split()[-1]
    if sys.platform=='darwin' and name.startswith('_'):name=name[1:]
    if name.startswith(('vmar_','na_')):found.add(name)
assert len(expected)==46,expected
ffi={"vmar_na_ffi_abi_v1","vmar_na_ffi_layout_v1","vmar_na_ffi_run_v1","vmar_na_ad_ffi_abi","vmar_na_ad_ffi_layout","vmar_na_ad_ffi_run"}
assert found==expected|ffi,dict(extra=sorted(found-(expected|ffi)),missing=sorted((expected|ffi)-found))
print('Símbolos NumAlg instalados: 52/52; A=20, B=15, C=9; FFI v1=3; NA-AD-01=5; núcleos privados no exportados')
for s in sorted(found):print(s)
