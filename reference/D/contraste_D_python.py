"""Use the installed Python package and the direct C23 CSV, not ctypes of native views."""
import csv,struct,sys,pathlib
from vmar_numalg import NumAlg,OPERATIONS
ROOT=pathlib.Path(__file__).resolve().parents[2]
def readbank(path):
 with open(path,newline='') as f:return list(csv.DictReader(f,delimiter='\t'))
def decode(s):return [] if s=='-' else [struct.unpack('>d',bytes.fromhex(x))[0] for x in s.split(';')]
def run(direct_path,out_path,bank=ROOT/'reference/D/ffi_bank.tsv'):
 na=NumAlg();expected={}
 with open(direct_path,newline='') as f:
  for r in csv.DictReader(f):
   key=(r['id'],int(r['index']));assert key not in expected;expected[key]=r['bits']
 rows=[];seen=set();ops=set()
 for r in readbank(bank):
  op,m,n,p,space=map(int,(r['op'],r['m'],r['n'],r['p'],r['space']));ops.add(op)
  buf={k:decode(r[k]) for k in ('a','b','c','d','e','params')};o=na.raw(op,m,n,p,space=space,**buf)
  assert len(o)==int(r['out_length']),r['id']
  for j,x in enumerate(o):
   key=(r['id'],j);bits=struct.pack('>d',x).hex();assert key in expected and bits==expected[key],(key,bits,expected.get(key));seen.add(key);rows.append({'id':r['id'],'index':j,'bits':bits})
  print(r['id'],'PASS Python-FFI')
 assert seen==set(expected) and ops==set(OPERATIONS.values())
 with open(out_path,'w',newline='') as f:w=csv.DictWriter(f,fieldnames=('id','index','bits'),lineterminator='\n');w.writeheader();w.writerows(rows)
 print(f'PASS Python-FFI: {len(readbank(bank))} casos; {len(rows)} valores bit a bit; {len(ops)} operaciones')
if __name__=='__main__':run(sys.argv[1],sys.argv[2])
