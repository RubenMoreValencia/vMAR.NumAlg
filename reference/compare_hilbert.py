"""Exact rational oracle for sealed paired inputs and actual native CSV.
Optional SciPy comparison uses the same data, not a regenerated matrix or RHS."""
from pathlib import Path
from fractions import Fraction as F
import argparse,csv,json,math
parser=argparse.ArgumentParser();parser.add_argument('csv');parser.add_argument('out');parser.add_argument('--scipy',action='store_true');args=parser.parse_args()
base=Path(__file__).resolve().parent
cases=json.loads((base/'B_paired/hilbert_input.json').read_text())['cases']
with open(args.csv) as f: native=list(csv.DictReader(f))
if args.scipy:import numpy as np,scipy.linalg as la

def solve_exact(a,b):
    n=len(b);m=[list(map(F,row))+[F(bi)] for row,bi in zip(a,b)]
    for j in range(n):
        k=next(i for i in range(j,n) if m[i][j]);m[j],m[k]=m[k],m[j];d=m[j][j];m[j]=[v/d for v in m[j]]
        for k in range(n):
            if k!=j:
                d=m[k][j];m[k]=[u-d*v for u,v in zip(m[k],m[j])]
    return [r[-1] for r in m]

def quality(a,b,x):
    z=list(map(F,x));r=[bi-sum(ai*xi for ai,xi in zip(row,z)) for row,bi in zip(a,b)]
    den=max(sum(map(abs,row)) for row in a)*max(map(abs,z))+max(map(abs,b))
    eta=float(max(map(abs,r))/den) if den else 0.
    ds=[sum(abs(ai)*abs(xi) for ai,xi in zip(row,z))+abs(bi) for row,bi in zip(a,b)]
    berr=float(max(abs(ri)/di if di else F(0) for ri,di in zip(r,ds)))
    return eta,berr,r

def ferr(x,ref):return float(max(abs(F(v)-r) for v,r in zip(x,ref))/max(map(abs,ref)))
rows=[]
for c in cases:
    n=c['n'];v=list(map(float.fromhex,c['a']));a=[list(map(F,v[i*n:(i+1)*n])) for i in range(n)];b=list(map(F,map(float.fromhex,c['b'])));ref=solve_exact(a,b)
    prev=None
    for method in ('initial','refine1','refine8'):
        rs=sorted((r for r in native if int(r['n'])==n and r['method']==method),key=lambda r:int(r['index']));assert [int(r['index']) for r in rs]==list(range(n))
        x=[float(r['x']) for r in rs];e,be,_=quality(a,b,x);first=rs[0]
        assert all(math.isfinite(v) for v in x);assert all(float(r['eta'])==e and float(r['berr'])==be for r in rs),(n,method,e,be,first)
        assert (prev is None and e<=1e-14) or (prev is not None and e<=prev),(n,method,e,prev)
        prev=e
        rows.append(dict(n=n,engine='NumAlg C23',method=method,eta=e,berr=be,forward_error=ferr(x,ref),rcond=float(first['rcond']),accepted=int(first['accepted']),warnings=first['warnings']))
    if args.scipy:
        ma=np.array(a,dtype=float);mb=np.array(b,dtype=float);lu,piv=la.lu_factor(ma);initial=la.lu_solve((lu,piv),mb);rc=1/np.linalg.cond(ma,np.inf)
        for method,budget in [('initial',0),('refine1',1),('refine8',8)]:
            x=initial.copy();e,be,r=quality(a,b,x);accepted=0
            for _ in range(budget):
                if e==0:break
                cand=x+la.lu_solve((lu,piv),np.array(r,dtype=float));ne,nb,nr=quality(a,b,cand)
                if ne>=e:break
                x,e,be,r=cand,ne,nb,nr;accepted+=1
            rows.append(dict(n=n,engine='SciPy external',method=method,eta=e,berr=be,forward_error=ferr(x,ref),rcond=rc,accepted=accepted,warnings=''))
assert len(native)==3*sum(c['n'] for c in cases)
with open(args.out,'w',newline='') as f:w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
print('Hilbert paired PASS: 9 native states; eta/berr exact-bit, non-increasing accepted criterion; forward errors against exact rational inputs')
