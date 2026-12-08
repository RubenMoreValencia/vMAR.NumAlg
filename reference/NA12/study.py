"""Independent references only: NumPy/SciPy/Fraction; operational calls use C23.
Synthetic test fields, not Piura observations. No alternative solver on error.
"""
import csv, math, random, sys
from fractions import Fraction as F
import numpy as np
from vmar_numalg import NumAlg
na=NumAlg();ad=na.differential();rng=random.Random(1201);rows=[]
def record(name,err,tol):
    err=float(err);assert math.isfinite(err) and err<=tol,(name,err,tol);rows.append((name,err,tol,'PASS'))
def cmp(name,a,b,tol=2e-12):
    a,b=np.asarray(a),np.asarray(b);record(name,np.linalg.norm(a-b)/max(1,np.linalg.norm(b)),tol)
# E01 exact rational products + explicit legacy route (all three contexts).
for domain,s in [('complex',-1),('dual',0),('split',1)]:
    ctx=na.structured(domain)
    for j in range(40):
        m,n,p=2+j%3,1+j%4,1+j%3
        gen=lambda r,c:[[math.ldexp(float(rng.randint(-1000,1000)),rng.randint(-30,30)) for _ in range(c)] for _ in range(r)]
        a,b,c,d=gen(m,n),gen(m,n),gen(n,p),gen(n,p)
        A=ctx.pair(a,b);B=ctx.pair(c,d);z=ctx.gemm(A,B);old=ctx.gemm_blocks(A,B)
        assert z==old
        for i in range(m):
            for h in range(p):
                u=sum(F(a[i][l])*F(c[l][h])+s*F(b[i][l])*F(d[l][h]) for l in range(n));v=sum(F(a[i][l])*F(d[l][h])+F(b[i][l])*F(c[l][h]) for l in range(n))
                assert z.real[i][h]==float(u) and z.imag[i][h]==float(v)
        record(f'E01_{domain}_{j}',0,0)
# Small explicit expression composer, not an AD tape. All derivatives C23.
class Jet:
    def __init__(self,x,t):self.x=[float(x)];self.t=[[float(v)] for v in t]
    def lift(self,y):return y if isinstance(y,Jet) else Jet(y,[0]*len(self.t))
    def bin(self,op,y):
        y=self.lift(y);v,t=ad.binary(op,self.x,self.t,y.x,y.t);return Jet(v[0],[r[0] for r in t])
    def un(self,op):
        v,t=ad.unary(op,self.x,self.t);return Jet(v[0],[r[0] for r in t])
    def __add__(self,y):return self.bin('add',y)
    __radd__=__add__
    def __sub__(self,y):return self.bin('sub',y)
    def __rsub__(self,y):return self.lift(y).bin('sub',self)
    def __mul__(self,y):return self.bin('mul',y)
    __rmul__=__mul__
    def __truediv__(self,y):return self.bin('div',y)
    def __neg__(self):return self.un('neg')
def evaljet(f,x,V):
    V=np.asarray(V);y=f(*[Jet(a,V[i,:]) for i,a in enumerate(x)]);return np.array([a.x[0] for a in y]),np.array([[t[0] for t in a.t] for a in y])
def lorenz(x,y,z):return [10*(y-x),x*(28-z)-y,x*y-(8/3)*z]
def lorJ(x,y,z):return np.array([[-10,10,0],[28-z,-1,-x],[y,x,-8/3]])
def trig(x,y):return [(x*y).un('sin')+y.un('cos'),x.un('cos')+ (x+y).un('sin')]
def trigJ(x,y):return np.array([[y*math.cos(x*y),x*math.cos(x*y)-math.sin(y)],[-math.sin(x)+math.cos(x+y),math.cos(x+y)]])
x=(-8.123456789,7.6543210988,28-.8888888889);val,j=evaljet(lorenz,x,np.eye(3));cmp('E02_Lorenz',j,lorJ(*x),0)
x=(.73,-.24);val,j=evaljet(trig,x,np.eye(2));cmp('E02_trig_reference',j,trigJ(*x),2e-15)
print('Lorenz J=',evaljet(lorenz,(-8.123456789,7.6543210988,28-.8888888889),np.eye(3))[1].tolist());print('trigonometric J=',j.tolist())
# E03 compare block and one-direction computation, plus analytic J*V.
for i in range(30):
    x=[rng.uniform(-3,3) for _ in range(3)];V=np.array([[rng.uniform(-2,2) for _ in range(1+i%8)] for _ in range(3)])
    _,y=evaljet(lorenz,x,V);ind=np.column_stack([evaljet(lorenz,x,V[:,q:q+1])[1][:,0] for q in range(V.shape[1])]);cmp(f'E03_scalar_block_{i}',y,ind,0);cmp(f'E03_JV_{i}',y,lorJ(*x)@V)
# E04 differentiated system: exact analytic identity and independent solver.
g=np.random.default_rng(1201)
for i in range(30):
    n=2+i%5;p=1+i%3;k=1+i%4;A=g.normal(size=(n,n))+n*np.eye(n);B=g.normal(size=(n,p));At=g.normal(size=(k,n,n));Bt=g.normal(size=(k,n,p));X=ad.solve(A,At,B,Bt);u=np.linalg.solve(A,B)
    cmp(f'E04_value_{i}',X[0],u);cmp(f'E04_residual_value_{i}',A@X[0],B)
    for q in range(k):
        cmp(f'E04_tangent_{i}_{q}',X[q+1],np.linalg.solve(A,Bt[q]-At[q]@u));cmp(f'E04_residual_tangent_{i}_{q}',A@X[q+1]+At[q]@X[0],Bt[q]);
        c=na.structured('dual');old=c.solve_blocks(c.pair(A,At[q]),c.pair(B,Bt[q]));cmp(f'E04_blocks_{i}_{q}',X[q+1],old.imag)
# E05 QR independent invariants; linear tangent flow (exact exponential diagonal) + Liouville.
for i in range(30):
    m,n=2+i%5,1+(i+2)%5;A=g.normal(size=(m,n));Q,R=map(np.asarray,(lambda f:(f['Q'],f['R']))(ad.qr(A)))
    cmp(f'E05_reconstruction_{i}',Q@R,A);cmp(f'E05_orthogonality_{i}',Q.T@Q,np.eye(min(m,n)));assert np.all(np.diag(R)>=0)
lam=[.03,-.002,-.035];h=.25;steps=400;Q=np.eye(3).tolist();sums=[0.]*3;M=np.diag([math.exp(h*x) for x in lam]).tolist()
for _ in range(steps):
    f=ad.qr(na.gemm(M,Q));Q=f['Q'];sums=[a+math.log(b) for a,b in zip(sums,f['diagonal'])]
ex=[v/(h*steps) for v in sums];cmp('E05_Lyapunov_linear',ex,lam,5e-15);record('E05_Liouville_linear',abs(sum(ex)-sum(lam)),5e-15);print('Lyapunov synthetic exact-flow',ex,'Liouville mismatch',abs(sum(ex)-sum(lam)))
# E06 synthetic backward Euler Newton with AD (not a production integrator).
# x'=-x, y'=-1000(y-tanh(x)); stage residual solved with native LU.
def field(x,y):return [-x,-1000*(y-x.un('tanh'))]
def be(h):
    x=np.array([1.,0.]);steps=round(1/h);maxres=0.;calls=0
    for _ in range(steps):
        z=x.copy()
        for it in range(12):
            val,J=evaljet(field,z,np.eye(2));calls+=1;res=z-x-h*val
            if np.linalg.norm(res,np.inf)<2e-12:break
            delta=np.array(na.solve((np.eye(2)-h*J).tolist(),(-res).tolist()))[:,0];z+=delta
        else:raise AssertionError('Newton failed')
        maxres=max(maxres,float(np.linalg.norm(res,np.inf)));x=z
    return x,maxres,calls
from scipy.integrate import solve_ivp
ref=solve_ivp(lambda t,z:[-z[0],-1000*(z[1]-math.tanh(z[0]))],(0,1),[1,0],method='Radau',rtol=1e-12,atol=1e-14).y[:,-1]
errors=[]
for h in [.05,.025,.0125]:
    y,res,calls=be(h);record(f'E06_Newton_residual_{h}',res,2e-12);errors.append(float(np.linalg.norm(y-ref)));print('BE',h,y.tolist(),'error',errors[-1],'field/J evaluations',calls)
assert errors[0]>errors[1]>errors[2];record('E06_step_refinement',errors[-1],.01)
J=[[874.36,0],[0,.59]];r=[[20],[40]];f=na.svd(J);d=na.tikhonov(f,[[-20],[-40]],1);cmp('E06_regularized_step',d,np.linalg.solve(np.array(J).T@J+np.eye(2),-np.array(J).T@r))
with open(sys.argv[1],'w',newline='') as f:
    w=csv.writer(f);w.writerow(['case','error','tolerance','status']);w.writerows(rows)
print(f'NA12 E01-E06 {len(rows)}/{len(rows)} PASS (synthetic, independent references)')
