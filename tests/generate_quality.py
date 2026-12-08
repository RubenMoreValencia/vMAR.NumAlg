"""Generate independent exact rational diagnostic fixtures. No NumAlg import."""
import math, random, struct, sys
from fractions import Fraction as F
from pathlib import Path
rng=random.Random(2026120702)
def f():
    while True:
        x=struct.unpack('>d',rng.getrandbits(64).to_bytes(8,'big'))[0]
        if math.isfinite(x):return x

def fixture(a,x,b):
    aa=[[F(v) for v in row] for row in a];xx=list(map(F,x));bb=list(map(F,b))
    rr=[abs(bi-sum(ai*xi for ai,xi in zip(row,xx))) for row,bi in zip(aa,bb)]
    den=max(sum(map(abs,row)) for row in aa)*max(map(abs,xx))+max(map(abs,bb))
    eta=float(max(rr)/den) if den else 0.
    comp=[sum(abs(ai)*abs(xi) for ai,xi in zip(row,xx))+abs(bi) for row,bi in zip(aa,bb)]
    berr=float(max((ri/di if di else F(0)) for ri,di in zip(rr,comp)))
    return eta,berr

def arr(a):return ','.join(float(v).hex() for v in a)
rows=[]
# Include structured exact zeros, subnormal midpoint and nonzero tiny residuals.
q=math.ulp(0.)
for a,x,b in [([[q]],[.5],[0]),([[1e16,1]],[1,1],[1e16]),([[0,0],[0,0]],[0,0],[0,0]),([[1,2],[3,4]],[1,2],[5,11]),([[q]],[q],[0]),([[q,1]],[.5,1],[1]),([[1,0],[0,q]],[1,1],[1,0])]: rows.append((a,x,b))
for k in range(200):
    m=rng.randrange(1,5);n=rng.randrange(1,5)
    # Some exact cancellation; other cases span the finite binary64 space.
    if k%3==0:
        a=[[rng.randint(-16,16)*2.**rng.randrange(-10,11) for _ in range(n)] for _ in range(m)];x=[rng.randint(-16,16)*2.**rng.randrange(-10,11) for _ in range(n)];b=[float(sum(F(ai)*F(xi) for ai,xi in zip(r,x))) for r in a];b[0]=math.nextafter(b[0],math.inf)
    else:a=[[f() for _ in range(n)] for _ in range(m)];x=[f() for _ in range(n)];b=[f() for _ in range(m)]
    rows.append((a,x,b))
lines=['#include "b_common.h"','int main(void){vmar_na_quality quality={0};']
for i,(a,x,b) in enumerate(rows,1):
    m,n=len(a),len(x);e,r=fixture(a,x,b)
    lines.append(f'{{double a[]={{{arr([v for row in a for v in row])}}},x[]={{{arr(x)}}},b[]={{{arr(b)}}};TEST("BQ{i:03}",vmar_nab_solution_quality(M(a,{m},{n}),V(x,{n}),V(b,{m}),&quality,BW)==OK&&bits_equal(quality.eta_inf,{e.hex()})&&bits_equal(quality.berr,{r.hex()})&&quality.available==3);}}')
lines.append('return finish();}')
Path(sys.argv[1] if len(sys.argv)>1 else Path(__file__).with_name('linear_quality_exact.c')).write_text('\n'.join(lines)+'\n')
