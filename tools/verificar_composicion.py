from pathlib import Path
import csv,hashlib
root=Path(__file__).resolve().parents[1]/'experiments/pinned'
with (root/'provenance.csv').open(newline='') as f: rows=list(csv.DictReader(f))
assert len(rows)==10
for r in rows:
 data=(root/r['repository']/r['path']).read_bytes()
 assert hashlib.sha256(data).hexdigest()==r['sha256']
 assert hashlib.sha1(b'blob '+str(len(data)).encode()+b'\0'+data).hexdigest()==r['git_blob']
print('Composición: 10/10 archivos coinciden con blobs consultados en MP-RG-001 y SHA-256 sellado.')
