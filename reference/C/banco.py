"""External mathematical references, not NumAlg production. Run from any cwd."""
import numpy as np, scipy, scipy.linalg as la, csv,json,sys
from pathlib import Path
from fractions import Fraction
P=Path(__file__).resolve().parent
rows=[]
def check(id,group,err,tol):
    err=float(err); tol=float(tol); rows.append(dict(id=id,group=group,error=err,tolerance=tol,status='PASS' if np.isfinite(err) and err<=tol else 'FAIL'))
def norm(a): return np.linalg.norm(a)
def rel(a,b): return norm(a-b)/max(norm(b),np.finfo(float).tiny)
def eigcase(id,a,expected):
    w,q=la.eigh(a); scale=max(np.max(np.abs(a)),1e-300)
    check(id+'a','eigen',norm(w/scale-np.array(expected)/scale),1e-12)
    check(id+'b','eigen',norm((a/scale)@q-q*(w/scale)),1e-12)
    check(id+'c','eigen',norm(q.T@q-np.eye(len(w))),1e-12)
eigcase('E01',np.array([[4.,3],[3,10]]),[7-3*np.sqrt(2),7+3*np.sqrt(2)])
eigcase('E02',np.diag([-2.,0,3]),[-2,0,3])
eigcase('E03',np.zeros((3,3)),[0,0,0])
eigcase('E04',np.array([[2.,1,0],[1,2,0],[0,0,3]]),[1,3,3])
eigcase('E05',np.array([[2.,1],[1,2]])*1e200,[1e200,3e200])
eigcase('E06',np.array([[2.,1],[1,2]])*1e-200,[1e-200,3e-200])
a=np.array([[2.,1,0],[1,2,0],[0,0,3]]); w,q=la.eigh(a); expected=np.eye(3)-np.outer([1,-1,0],[1,-1,0])/2
check('E07','eigen',norm(q[:,1:]@q[:,1:].T-expected),1e-12)
fixtures=[('S01',np.diag([4.,2,0]),[4,2,0]),('S02',np.array([[1.,2],[2,4],[3,6]]),[np.sqrt(70),0]),('S03',np.array([[1.,2,3],[2,4,6]]),[np.sqrt(70),0]),('S04',np.zeros((4,2)),[0,0]),('S05',np.diag([1.,1e-12]),[1,1e-12]),('S06',np.diag([1e200,1e-200]),[1e200,1e-200]),('S07',np.array([[3.,0],[4,0],[0,2]]),[5,2])]
for id,a,expected in fixtures:
    u,s,vt=la.svd(a,full_matrices=False,lapack_driver='gesvd'); k=len(s); scale=max(np.max(np.abs(a)),1e-300)
    check(id+'a','svd',norm(s/scale-np.asarray(expected)/scale),1e-12)
    check(id+'b','svd',norm((u*(s/scale))@vt-a/scale),1e-12)
    check(id+'c','svd',norm(u.T@u-np.eye(k)),1e-12)
    check(id+'d','svd',norm(vt@vt.T-np.eye(k)),1e-12)
# Tiny singular value is a separate relative check; not hidden by global scale.
a=np.diag([1e200,1e-200]); s=la.svdvals(a); check('S08','svd',abs(s[1]/1e-200-1),1e-12)
# Truncated model A_r distinct from A. Exact rank-one fixtures for MP identities.
for id,a in [('P01',fixtures[1][1]),('P02',fixtures[2][1]),('P03',np.zeros((3,2)))]:
    u,s,vt=la.svd(a,full_matrices=False); keep=s>max(a.shape)*2**-53*s[0]; z=(vt[keep].T/s[keep])@u[:,keep].T
    check(id+'a','pinv',norm(a@z@a-a),1e-12); check(id+'b','pinv',norm(z@a@z-z),1e-12)
    check(id+'c','pinv',norm((a@z).T-a@z),1e-12); check(id+'d','pinv',norm((z@a).T-z@a),1e-12)
    check(id+'e','subspace',norm((a@z)@(a@z)-a@z),1e-12)
    check(id+'f','subspace',norm(a@(np.eye(a.shape[1])-z@a)),1e-12)
a=np.diag([1.,1e-8,1e-12]); s=la.svdvals(a)
for i,t in enumerate([0.,1e-13,1e-10,1e-6,1.]): check('R%02d'%i,'rank',abs(np.count_nonzero(s>t)-[3,3,2,1,0][i]),0)
a=np.array([[1.,1,0],[0,0,2]]); b=np.array([2.,4.]); x=la.lstsq(a,b,lapack_driver='gelsd')[0]
check('L01','least_squares',norm(x-[1,1,2]),1e-12); check('L02','least_squares',norm(a@x-b),1e-12); check('L03','least_squares',abs(x@np.array([1.,-1,0])),1e-12)
a=np.array([[1.,2],[2,4],[3,6]]); b=np.array([1.,0,1]); x=la.lstsq(a,b)[0]; check('L04','least_squares',norm(a.T@(a@x-b)),1e-12); check('L05','least_squares',abs(x@np.array([2.,-1])),1e-12)
# Analytic inverse problem, fixed perturbation, no tuning on hidden test.
s=np.array([1.,1e-2,1e-4]); a=np.diag(s); true=np.ones(3); b=a@true+np.array([0,0,1e-3]); reg=[]
for i,lam in enumerate([0.,1e-5,1e-4,1e-3,1e-2,1e-1,1.]):
    x=(s/(s*s+lam*lam))*b
    ref=np.array([float(Fraction(float(si))*Fraction(float(bi))/(Fraction(float(si))**2+Fraction(float(lam))**2)) for si,bi in zip(s,b)])
    check('T%02d'%i,'regularization',norm(x-ref),1e-12)
    check('G%02d'%i,'regularization',norm(a.T@(a@x-b)+lam*lam*x),1e-12)
    reg.append(dict(lambda_=lam,residual=norm(a@x-b),solution_norm=norm(x),forward_error=norm(x-true),objective=norm(a@x-b)**2+lam*lam*norm(x)**2))
# Nonsymmetric future reference only.
for id,a,expected in [('N01',np.array([[0.,-1],[1,0]]),[-1j,1j]),('N02',np.array([[1.,1],[0,1]]),[1,1])]:
    t,q=la.schur(a,output='real'); w=la.eigvals(t)
    check(id+'a','future_schur',norm(a-q@t@q.T),1e-12); check(id+'b','future_schur',norm(q.T@q-np.eye(2)),1e-12); check(id+'c','future_schur',norm(np.sort_complex(w)-np.sort_complex(expected)),1e-12)
for name,data in [('resultados.csv',rows),('regularizacion.csv',reg)]:
    with (P/name).open('w',newline='') as f: wr=csv.DictWriter(f,fieldnames=list(data[0]));wr.writeheader();wr.writerows(data)
summary=dict(total=len(rows),passed=sum(r['status']=='PASS' for r in rows),python=sys.version.split()[0],numpy=np.__version__,scipy=scipy.__version__,motor='external references, no NumAlg C23')
(P/'resumen.json').write_text(json.dumps(summary,indent=2)+'\n'); print(summary)
assert summary['total']==summary['passed'], [r for r in rows if r['status']!='PASS']
