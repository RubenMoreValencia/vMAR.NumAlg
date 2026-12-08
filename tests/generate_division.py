"""Independent rational quotient cases for the triangular solver; binary64 RN-even."""
import math, random, struct, sys
from fractions import Fraction as F
from pathlib import Path
rng=random.Random(2026120703)
def finite():
    while True:
        x=struct.unpack('>d',rng.getrandbits(64).to_bytes(8,'big'))[0]
        if math.isfinite(x):return x
q=math.ulp(0.)
rows=[(q,2.),(-q,2.),(3*q,2.),(q,q),(1.,q),(-1.,q),(1.,3.),(2.,3.),(0.,-1.),(1.,-3.),(-1.,-3.),(sys.float_info.max,.5),(sys.float_info.max,1.)]
for i in range(180):
    b,d=finite(),finite()
    if not d:d=q
    rows.append((b,d))
lines=['#include "b_common.h"','int main(void){double o=77;']
for i,(b,d) in enumerate(rows,1):
    try:v=float(F(b)/F(d)); overflow=not math.isfinite(v)
    except OverflowError:overflow=True
    expect='VMAR_NA_ERR_RANGE&&o==77' if overflow else 'OK&&bits_equal(o,'+v.hex()+')'
    lines.append(f'{{double b={b.hex()},d={d.hex()};o=77;TEST("BD{i:03}",vmar_nab_tri_solve(M(&d,1,1),VMAR_NA_LOWER,0,VMAR_NA_NO_TRANS,M(&b,1,1),MO(&o,1,1),BW)=={expect});}}')
lines+=['{double a[]={1,0,-DBL_MAX,DBL_MAX},b[]={1,DBL_MAX},x[2];TEST("BD-overflow numerator",vmar_nab_tri_solve(M(a,2,2),VMAR_NA_LOWER,0,VMAR_NA_NO_TRANS,M(b,2,1),MO(x,2,1),BW)==OK&&x[0]==1&&x[1]==2);}',
'{double a[]={1,0,DBL_TRUE_MIN,DBL_TRUE_MIN},b[]={.5,0},x[2];TEST("BD-subnormal numerator",vmar_nab_tri_solve(M(a,2,2),VMAR_NA_LOWER,0,VMAR_NA_NO_TRANS,M(b,2,1),MO(x,2,1),BW)==OK&&x[0]==.5&&x[1]==-.5);}',
'return finish();}']
Path(sys.argv[1] if len(sys.argv)>1 else Path(__file__).with_name('linear_division_exact.c')).write_text('\n'.join(lines)+'\n')
