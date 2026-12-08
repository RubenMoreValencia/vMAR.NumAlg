from vmar_numalg import NumAlg
import math
na=NumAlg()
for domain in ('complex','dual','split'):
    ctx=na.structured(domain)
    a=ctx.pair([[2]],[[3]]); b=ctx.pair([[1]],[[-2]])
    print(domain,ctx.gemm(a,b))
cx=na.structured(); A=cx.cartesian([[1+1j,0],[0,2-1j]])
b=cx.cartesian([[3+1j],[1+3j]])
print('solve',cx.solve(A,b).as_complex())
print('polar',cx.to_polar(cx.from_polar(5,math.atan2(4,3))))
print('eigh',cx.eigh_values(cx.cartesian([[2,1j],[-1j,2]]))['values'])
# Tangent of f(x)=x^2 at 3 in direction 1: (3+eps)^2=9+6eps.
d=na.structured('dual'); x=d.pair([[3]],[[1]])
print('dual polynomial',d.gemm(x,x))
