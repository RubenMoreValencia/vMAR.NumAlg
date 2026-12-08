'''External reference bank, not NumAlg implementation.''' 
import csv, json, sys, warnings
from pathlib import Path
from fractions import Fraction as F
import numpy as np
import scipy.linalg as la
import scipy
ROOT=Path(__file__).resolve().parent
rows=[]
def check(id,group,metric,value,limit):
    value=float(value); limit=float(limit)
    rows.append(dict(id=id,grupo=group,metrica=metric,valor=value,umbral=limit,estado='PASS' if np.isfinite(value) and value<=limit else 'FAIL'))
def norm(x): return float(np.linalg.norm(x,np.inf))
def exact_solve(A,b):
    a=[[F(float(v)) for v in r]+[F(float(t))] for r,t in zip(A,b)]; n=len(a)
    for k in range(n):
        p=next(i for i in range(k,n) if a[i][k]); a[k],a[p]=a[p],a[k]; d=a[k][k]; a[k]=[v/d for v in a[k]]
        for i in range(n):
            if i!=k:
                d=a[i][k]; a[i]=[u-d*v for u,v in zip(a[i],a[k])]
    return [r[-1] for r in a]
def residual(A,x,b): return np.array([float(F(float(bi))-sum((F(float(a))*F(float(t)) for a,t in zip(r,x)),F(0))) for r,bi in zip(A,b)])
def eta(A,x,b):
    d=norm(A)*norm(x)+norm(b); return norm(residual(A,x,b))/d if d else 0.
T=1e-12
L=np.array([[2.,0,0],[3,1,0],[1,-1,4]]); b=np.array([4.,7,9]); x=np.array([2.,1,2]);
check('T01','triangular','error',norm(la.solve_triangular(L,b,lower=True)-x),T)
check('T02','triangular','error',norm(la.solve_triangular(L.T,L.T@x)-x),T)
check('T03','triangular','multiple RHS',norm(la.solve_triangular(L,L@np.column_stack([x,2*x]),lower=True)-np.column_stack([x,2*x])),T)
A=np.array([[0.,2],[1,3]]); b=np.array([4.,7]);
for i,M in enumerate([A,np.array([[4.,1],[2,3]]),np.array([[0.,1,2],[2,3,1],[1,0,4]])],1):
    P,l,u=la.lu(M); check(f'L{i:02}','LU','reconstruccion',norm(P@l@u-M)/norm(M),T)
    rhs=M@np.arange(1.,len(M)+1); z=la.solve(M,rhs); ref=np.array([float(v) for v in exact_solve(M,rhs)]); check(f'S{i:02}','solve','error respecto racional',norm(z-ref),T)
check('S04','solve','multiple RHS',norm(la.solve(A,A@np.eye(2))-np.eye(2)),T)
for i,M in enumerate([np.array([[1.,2],[3,4],[5,7]]),np.array([[1.,2,3],[4,5,7]]),np.eye(3),np.array([[1.,2],[2,4],[3,6]])],1):
    q,r,p=la.qr(M,pivoting=True,mode='economic'); check(f'Q{i:02}a','QR','reconstruccion',norm(M[:,p]-q@r)/norm(M),T); check(f'Q{i:02}b','QR','ortogonalidad',norm(q.T@q-np.eye(q.shape[1])),T)
M=np.array([[1.,0],[1,1],[1,2]]); b=np.array([1.,2,2]); z=la.lstsq(M,b)[0]; check('LS01','minimos cuadrados','solucion analitica',norm(z-np.array([7/6,1/2])),T); check('LS02','minimos cuadrados','estacionariedad',norm(M.T@(b-M@z)),T)
q,r,p=la.qr(M,pivoting=True,mode='economic'); y=q@(q.T@b); check('P01','proyeccion','ortogonalidad residual',norm(M.T@(b-y)),T); check('P02','proyeccion','idempotencia',norm(q@(q.T@y)-y),T)
for i,M in enumerate([np.array([[4.,2],[2,3]]),np.eye(3),np.array([[4.,1,0],[1,3,1],[0,1,2]])],1):
    l=la.cholesky(M,lower=True); check(f'C{i:02}','Cholesky','reconstruccion',norm(l@l.T-M)/norm(M),T)
for id,M,expected in [('C04',np.array([[1.,2],[2,1]]),True),('C05',np.array([[1.,1],[1,1]]),True)]:
    try: la.cholesky(M); failed=False
    except la.LinAlgError: failed=True
    check(id,'Cholesky','rechazo no SPD',float(failed!=expected),0)
for i,(M,sign,log) in enumerate([(A,-1,np.log(2)),(np.diag([2.,3]),1,np.log(6)),(np.diag([1e200,1e200]),1,400*np.log(10)),(np.diag([1e-200,1e-200]),1,-400*np.log(10)),(np.array([[1.,2],[2,4]]),0,-np.inf)],1):
    s,d=np.linalg.slogdet(M); check(f'D{i:02}a','determinante','signo',abs(s-sign),0); check(f'D{i:02}b','determinante','logabs',0 if d==log else abs(d-log),T)
for i,M in enumerate([np.eye(3),np.diag([1.,1e-6]),np.diag([1.,1e-12])],1):
    expected=1/min(np.diag(M)); check(f'K{i:02}','condicion','error relativo kappa_inf',abs(np.linalg.cond(M,np.inf)/expected-1),T)
hilbert=[]
for n in [3,6,10]:
    M=la.hilbert(n); b=M@np.ones(n); z=la.solve(M,b); ref=np.array([float(t) for t in exact_solve(M,b)]); e=eta(M,z,b); e0=norm(z-ref)/norm(ref); corr=la.solve(M,residual(M,z,b)); candidate=z+corr; e1=eta(M,candidate,b); chosen=candidate if e1<e else z
    check(f'H{n:02}','Hilbert','error hacia atras',e,1e-14); check(f'R{n:02}','refinamiento','no empeora eta',max(0,eta(M,chosen,b)-e),0)
    hilbert.append(dict(n=n,kappa_inf=float(np.linalg.cond(M,np.inf)),eta=e,error_relativo_racional=e0,eta_refinado=eta(M,chosen,b),error_relativo_refinado=norm(chosen-ref)/norm(ref),aceptado=bool(e1<e)))
# Vandermonde de diferencias finitas: momentos de derivada primera
nodes=np.arange(-2.,3.); V=np.array([nodes**k for k in range(5)]); rhs=np.array([0.,1,0,0,0]); z=la.solve(V,rhs); check('V01','EQUDIF','pesos analiticos',norm(z-np.array([1,-8,0,8,-1])/12),T)
with (ROOT/'resultados.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=rows[0]); w.writeheader(); w.writerows(rows)
with (ROOT/'hilbert.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=hilbert[0]); w.writeheader(); w.writerows(hilbert)
s=dict(total=len(rows),passed=sum(r['estado']=='PASS' for r in rows),numpy=np.__version__,scipy=scipy.__version__,python=sys.version.split()[0],motor='referencias externas SciPy/NumPy y Fraction; no NumAlg C23')
(ROOT/'resumen.json').write_text(json.dumps(s,indent=2)+'\n'); print(s); sys.exit(s['passed']!=s['total'])
