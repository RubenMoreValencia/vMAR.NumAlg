"""Five scientific compositions from the installed Python consumer.
EQUDIF trajectory and vMAR Hessian are actual outputs from compose_D.c.
Expected native outputs are taken from the same-platform C23 consumer.
"""
import csv,struct,sys,pathlib,json,math
from vmar_numalg import NumAlg
ROOT=pathlib.Path(__file__).resolve().parents[1]
na=NumAlg();source=sys.argv[1];out=sys.argv[2]
with open(source,newline='') as f: records=list(csv.DictReader(f))
ref={}
for r in records:ref.setdefault((r['case'],r['field']),[]).append((int(r['index']),r['bits']))
for key,vals in ref.items():assert [i for i,_ in vals]==list(range(len(vals))),key
rows=[]
def dec(h):return struct.unpack('>d',bytes.fromhex(h))[0]
def val(case,field):return [dec(h) for _,h in ref[(case,field)]]
def check(case,field,values):
 v=list(values);ex=ref[(case,field)];assert len(v)==len(ex),(case,field)
 for j,x in enumerate(v):
  bits=struct.pack('>d',x).hex();assert bits==ex[j][1],(case,field,j,bits,ex[j][1]);rows.append(dict(case=case,field=field,index=j,bits=bits,value=x))
def flat(x):return [v for row in x for v in row]
def reshape(x,m,n):return [x[i*n:(i+1)*n] for i in range(m)]
# E01: derive weights using NumAlg, then use actual C23 EQUDIF samples.
V=[[float(t**i) for t in range(-2,3)] for i in range(5)]
w=flat(na.solve(V,[0,1,0,0,0]));check('E01','weights',w)
d=na.dot(w,val('E01','samples'))/val('E01','h')[0];check('E01','derivative',[d]);assert abs(d-val('E01','analytic_derivative')[0])<1e-6
print('E01 PASS Python: EQUDIF samples + NumAlg weights')
H=reshape(val('E02','hessian'),2,2);e=na.eigh(H);check('E02','eigenvalues',e['values']);check('E02','residual',[e['quality']['residual_left']]);assert max(abs(a-b) for a,b in zip(e['values'],[7-3*math.sqrt(2),7+3*math.sqrt(2)]))<1e-12
print('E02 PASS Python: vMAR Hessian + NumAlg eigensystem')
case=next(c for c in json.loads((ROOT/'reference/B_paired/hilbert_input.json').read_text())['cases'] if c['n']==10);a=reshape([float.fromhex(x) for x in case['a']],10,10);b=[float.fromhex(x) for x in case['b']];f=na.lu(a);initial=flat(na.lu_solve(f,b));check('E03','initial',initial)
prev=1
for budget in (0,1,8):
 r=na.lu_refine(a,f,b,initial,max_iterations=budget);q=r['quality'];check('E03',f'x{budget}',r['x']);check('E03',f'quality{budget}',[q[k] for k in ('eta_inf','berr','rcond_inf','iterations','available','warnings')]);assert q['eta_inf']<=prev;prev=q['eta_inf']
print('E03 PASS Python: same sealed Hilbert confirmed states')
f=na.svd([[1,1,0],[0,0,2]]);check('E04','solution',flat(na.lstsq(f,[2,4])));check('E04','null_motion',flat(na.project(f,[1,-1,0],'right_null')))
print('E04 PASS Python: redundant Jacobian')
f=na.svd([[1,0,0],[0,.01,0],[0,0,.0001]])
for label,eps in [('positive',.001),('negative',-.001)]:
 x=flat(na.tikhonov(f,[1,.01,.0001+eps],.001));check('E05',label,x)
 # independent diagonal reference
 for xi,s,b in zip(x,[1,.01,.0001],[1,.01,.0001+eps]):assert abs(xi-s*b/(s*s+1e-6))<1e-12
print('E05 PASS Python: Tikhonov with two noise directions')
with open(out,'w',newline='') as f:w=csv.DictWriter(f,fieldnames=('case','field','index','bits','value'));w.writeheader();w.writerows(rows)
print(f'PASS composición Python-C23: 5/5 experiencias; {len(rows)} valores bit a bit')
