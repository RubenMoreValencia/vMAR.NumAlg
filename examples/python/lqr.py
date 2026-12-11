"""Numerical consumer. The production control loop belongs to CtrlMov."""
from vmar_numalg import NumAlg
from math import sqrt
na=NumAlg()
a=[[0.,1.],[0.,0.]]
b=[[0.],[1.]]
q=[[1.,0.],[0.,1.]]
r=[[1.]]
c=na.care(a,b,q,r)
assert max(abs(x-y) for x,y in zip(c['K'][0],[1.,sqrt(3)]))<1e-12
print('CARE',c)
h=.1
e=na.expm([[0.,h,0.],[0.,0.,h],[0.,0.,0.]])['X']
ad=[row[:2] for row in e[:2]]
bd=[[row[2]] for row in e[:2]]
assert abs(bd[0][0]-h*h/2)<1e-14
d=na.dare(ad,bd,q,r)
print('Ad',ad,'Bd',bd,'DARE',d)
p,v=1.,0.
for _ in range(200):
    u=-sum(k*state for k,state in zip(d['K'][0],(p,v)))
    p,v=p+h*v+h*h*u/2,v+h*u
print('200 steps:',p,v)
assert max(abs(p),abs(v))<1e-6
