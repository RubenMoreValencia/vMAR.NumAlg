import numpy as np, csv, sys
from fractions import Fraction
from vmar_numalg import NumAlg, NumAlgError
na=NumAlg();cx=na.structured();rng=np.random.default_rng(20261208); rows=[]
def check(name,a,b,rtol=1e-10):
    a,b=np.asarray(a),np.asarray(b); err=float(np.linalg.norm(a-b)/max(1.,np.linalg.norm(b))); assert err<=rtol,(name,err);rows.append((name,err,'PASS'))
for i in range(20):
    m,n,p=(2+i%4,2+(i+1)%4,1+i%3)
    A=rng.normal(size=(m,n))+1j*rng.normal(size=(m,n)); B=rng.normal(size=(n,p))+1j*rng.normal(size=(n,p));D=rng.normal(size=(m,p))+1j*rng.normal(size=(m,p))
    a,b,d=map(cx.cartesian,(A,B,D))
    check(f'gemm{i}',cx.gemm(a,b).as_complex(),A@B)
    check(f'pinv{i}',cx.pinv(a).as_complex(),np.linalg.pinv(A))
    check(f'lstsq{i}',cx.lstsq(a,d).as_complex(),np.linalg.lstsq(A,D,rcond=1e-14)[0])
    l=.05; check(f'tikhonov{i}',cx.tikhonov(a,d,l).as_complex(),np.linalg.solve(A.conj().T@A+l*l*np.eye(n),A.conj().T@D))
    check(f'rank{i}',cx.rank(a)['rank'],np.linalg.matrix_rank(A))
    H=A.conj().T@A; H=(H+H.conj().T)*.5;check(f'eigh{i}',cx.eigh_values(cx.cartesian(H))['values'],np.linalg.eigvalsh(H))
    S=A[:min(m,n),:min(m,n)]; rhs=D[:len(S)];check(f'solve{i}',cx.solve(cx.cartesian(S),cx.cartesian(rhs)).as_complex(),np.linalg.solve(S,rhs))
    check(f'dot{i}',cx.dot(a,a),np.vdot(A,A))
for i in range(12):
    m,n=2+i%4,2+(i+1)%4
    A=(rng.integers(-3,4,size=(m,1))+1j*rng.integers(-3,4,size=(m,1)))@(rng.integers(-3,4,size=(1,n))+1j*rng.integers(-3,4,size=(1,n)))
    a=cx.cartesian(A)
    for name, call, expected in [('rank',lambda:cx.rank(a)['rank'],np.linalg.matrix_rank(A)),('pinv',lambda:cx.pinv(a).as_complex(),np.linalg.pinv(A,rcond=1e-14))]:
        try: check(f'deficient_{name}{i}',call(),expected)
        except NumAlgError as e:
            if e.code!=14: raise
            rows.append((f'deficient_{name}{i}', '', 'ERR_NO_CONVERGENCE'))
    if i==9:
        for tol,sw in [(8*2**-53,100),(8*2**-53,500),(1e-12,500)]:
            try: print('deficient9 explicit profile',tol,sw,cx.rank(a,rotation_rtol=tol,max_sweeps=sw)['rank'])
            except NumAlgError as e: print('deficient9 explicit profile',tol,sw,e)
for mode,s in [('complex',-1),('dual',0),('split',1)]:
    c=na.structured(mode)
    for i in range(40):
        # dyadic inputs, independently rounded rational reference for each output component.
        x,y,u,v=[rng.integers(-1000,1000,size=(3,3)).astype(float)*2.**rng.integers(-20,20,size=(3,3)) for _ in range(4)]
        R=c.gemm(c.pair(x,y),c.pair(u,v)); exp=[]
        for j in range(3):
            for k in range(3):
                f=lambda z:Fraction(float(z)); re=sum(f(x[j,h])*f(u[h,k])+s*f(y[j,h])*f(v[h,k]) for h in range(3));im=sum(f(x[j,h])*f(v[h,k])+f(y[j,h])*f(u[h,k]) for h in range(3));assert R.real[j][k]==float(re) and R.imag[j][k]==float(im)
        rows.append((f'{mode}_fraction_{i}',0.,'PASS'))
with open(sys.argv[1],'w') as f:
    w=csv.writer(f);w.writerow(['case','relative_error_or_exact_zero','status']);w.writerows(rows)
print(f'{sum(r[2]=="PASS" for r in rows)}/{len(rows)} PASS; 184 NumPy requests; 120 Fraction matrix cases (2160 component values); failures explicitly recorded')
