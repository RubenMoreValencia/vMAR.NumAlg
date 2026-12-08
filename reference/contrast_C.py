"""Independent NumPy/SciPy/analytic comparison against installed C23. No runtime dependency of NumAlg."""
import ctypes as c, sys, csv, pathlib, math
from fractions import Fraction
import numpy as np
import scipy.linalg as la
D=c.c_double; Z=c.c_size_t; P=c.POINTER(D); I=c.POINTER(Z)
class Mat(c.Structure): _fields_=[('data',P),('rows',Z),('cols',Z),('rs',Z),('cs',Z),('cap',Z)]
class Vec(c.Structure): _fields_=[('data',P),('n',Z),('s',Z),('cap',Z)]
class Work0(c.Structure): _fields_=[('data',P),('cap',Z)]
class Work(c.Structure): _fields_=[('real',Work0),('index',I),('cap',Z)]
class Config(c.Structure): _fields_=[('tol',D),('sweeps',Z)]
class Policy(c.Structure): _fields_=[('atol',D),('rtol',D)]
class Rank(c.Structure): _fields_=[('rank',Z),('threshold',D)]
class Quality(c.Structure): _fields_=[('sweeps',Z),('rec',D),('orthl',D),('orthr',D),('resl',D),('resr',D),('available',c.c_uint32),('warnings',c.c_uint32)]
lib=c.CDLL(str(pathlib.Path(sys.argv[1]).resolve()))
def bind(name,args):
 f=getattr(lib,'vmar_nac_'+name); f.argtypes=args; f.restype=c.c_int; return f
workspace=bind('workspace_required',[Z,Z,Z,c.POINTER(Z),c.POINTER(Z)])
eigh=bind('eigh',[Mat,Config,Vec,Mat,c.POINTER(Quality),Work]); svd=bind('svd',[Mat,Config,Mat,Vec,Mat,c.POINTER(Quality),Work]); rank=bind('rank',[Vec,Policy,c.POINTER(Rank)])
pinv=bind('pinv',[Mat,Vec,Mat,Policy,Mat,Work]); ls=bind('lstsq',[Mat,Vec,Mat,Policy,Mat,Mat,Work]); project=bind('project',[Mat,Vec,Mat,Policy,c.c_int,Mat,Mat,Work]); basis=bind('basis',[Mat,Vec,Mat,Policy,c.c_int,Mat,Work]); reg=bind('tikhonov',[Mat,Vec,Mat,D,Mat,Mat,Work])
def mat(a):
 assert a.ndim==2 and a.dtype==np.float64 and a.flags.c_contiguous
 return Mat(a.ctypes.data_as(P),*a.shape,a.shape[1],1,a.size)
def vec(a): return Vec(a.ctypes.data_as(P),a.size,1,a.size)
def work(m,n,p=1):
 d=Z(); i=Z(); assert workspace(m,n,p,c.byref(d),c.byref(i))==0
 return Work(Work0((D*d.value)(),d.value),(Z*i.value)(),i.value)
def call_e(a):
 a=np.ascontiguousarray(a,dtype=float); n=len(a); s=np.empty(n); q=np.empty_like(a); z=Quality(); st=eigh(mat(a),Config(8*2**-53,100),vec(s),mat(q),c.byref(z),work(n,n)); assert st==0,('eigh',a,st); return s,q,z
def call_s(a):
 a=np.ascontiguousarray(a,dtype=float); m,n=a.shape;k=min(m,n);u=np.empty((m,k));s=np.empty(k);v=np.empty((k,n));z=Quality(); st=svd(mat(a),Config(8*2**-53,100),mat(u),vec(s),mat(v),c.byref(z),work(m,n)); assert st==0,('svd',a,st);return u,s,v,z
def solve(u,s,v,b,pol,lam=None):
 b=np.ascontiguousarray(b,dtype=float).reshape(len(u),-1);x=np.empty((v.shape[1],b.shape[1]));args=(mat(u),vec(s),mat(v));w=work(len(u),v.shape[1],b.shape[1]);st=ls(*args,pol,mat(b),mat(x),w) if lam is None else reg(*args,lam,mat(b),mat(x),w);assert st==0,st;return x
rows=[]
def check(id,group,err,tol=1e-12):
 err=float(err);rows.append(dict(id=id,group=group,error=err,tolerance=tol,status='PASS' if np.isfinite(err) and err<=tol else 'FAIL'))
def norm(a):return np.linalg.norm(a)
for id,a,ex in [('E01',[[4,3],[3,10]],[7-3*np.sqrt(2),7+3*np.sqrt(2)]),('E02',np.diag([-2.,0,3]),[-2,0,3]),('E03',np.zeros((3,3)),[0,0,0]),('E04',[[2,1,0],[1,2,0],[0,0,3]],[1,3,3]),('E05',np.array([[2.,1],[1,2]])*1e200,[1e200,3e200]),('E06',np.array([[2.,1],[1,2]])*1e-200,[1e-200,3e-200])]:
 a=np.array(a,dtype=float);s,q,z=call_e(a);scale=max(np.max(np.abs(a)),1e-300);check(id+'a','eigen',norm(s/scale-np.array(ex)/scale));check(id+'b','eigen',norm((a/scale)@q-q*(s/scale)));check(id+'c','eigen',norm(q.T@q-np.eye(len(s))))
a=np.array([[2.,1,0],[1,2,0],[0,0,3]]);s,q,z=call_e(a);check('E07','eigen',norm(q[:,1:]@q[:,1:].T-(np.eye(3)-np.outer([1,-1,0],[1,-1,0])/2)))
fixtures=[('S01',np.diag([4.,2,0]),[4,2,0]),('S02',np.array([[1.,2],[2,4],[3,6]]),[np.sqrt(70),0]),('S03',np.array([[1.,2,3],[2,4,6]]),[np.sqrt(70),0]),('S04',np.zeros((4,2)),[0,0]),('S05',np.diag([1.,1e-12]),[1,1e-12]),('S06',np.diag([1e200,1e-200]),[1e200,1e-200]),('S07',np.array([[3.,0],[4,0],[0,2]]),[5,2])]
for id,a,ex in fixtures:
 u,s,v,z=call_s(a);k=len(s);scale=max(np.max(np.abs(a)),1e-300);check(id+'a','svd',norm(s/scale-np.array(ex)/scale));check(id+'b','svd',norm((u*(s/scale))@v-a/scale));check(id+'c','svd',norm(u.T@u-np.eye(k)));check(id+'d','svd',norm(v@v.T-np.eye(k)))
u,s,v,z=call_s(np.diag([1e200,1e-200]));check('S08','svd',abs(s[1]/1e-200-1))
for id,a in [('P01',fixtures[1][1]),('P02',fixtures[2][1]),('P03',np.zeros((3,2)))]:
 u,s,v,z=call_s(a);p=Policy(0,max(a.shape)*2**-53);g=np.empty((a.shape[1],a.shape[0]));assert pinv(mat(u),vec(s),mat(v),p,mat(g),work(*a.shape))==0
 check(id+'a','pinv',norm(a@g@a-a));check(id+'b','pinv',norm(g@a@g-g));check(id+'c','pinv',norm((a@g).T-a@g));check(id+'d','pinv',norm((g@a).T-g@a));check(id+'e','subspace',norm((a@g)@(a@g)-a@g));check(id+'f','subspace',norm(a@(np.eye(a.shape[1])-g@a)))
s=np.array([1.,1e-8,1e-12]);
for i,t in enumerate([0.,1e-13,1e-10,1e-6,1.]):
 r=Rank();assert rank(vec(s),Policy(0,t),c.byref(r))==0;check('R%02d'%i,'rank',abs(r.rank-[3,3,2,1,0][i]),0)
a=np.array([[1.,1,0],[0,0,2]]);u,s,v,z=call_s(a);b=np.array([2.,4.]);x=solve(u,s,v,b,Policy(0,1e-14)).ravel();check('L01','least_squares',norm(x-[1,1,2]));check('L02','least_squares',norm(a@x-b));check('L03','least_squares',abs(x@np.array([1.,-1,0])))
a=np.array([[1.,2],[2,4],[3,6]]);u,s,v,z=call_s(a);b=np.array([1.,0,1]);x=solve(u,s,v,b,Policy(0,1e-14)).ravel();check('L04','least_squares',norm(a.T@(a@x-b)));check('L05','least_squares',abs(x@np.array([2.,-1])))
a=np.diag([1.,1e-2,1e-4]);b=np.diag(a)+np.array([0,0,1e-3]);u,s,v,z=call_s(a);regrows=[]
for i,lam in enumerate([0.,1e-5,1e-4,1e-3,1e-2,1e-1,1.]):
 if i==0:x=solve(u,s,v,b,Policy(0,0)).ravel()
 else:x=solve(u,s,v,b,Policy(0,0),lam).ravel()
 ref=np.array([float(Fraction(float(si))*Fraction(float(bi))/(Fraction(float(si))**2+Fraction(float(lam))**2)) for si,bi in zip(s,b)])
 if i:check('T%02d'%i,'regularization',norm(x-ref));check('G%02d'%i,'regularization',norm(a.T@(a@x-b)+lam*lam*x))
 regrows.append(dict(lambda_=lam,residual=norm(a@x-b),solution_norm=norm(x),forward_error=norm(x-1),objective=norm(a@x-b)**2+lam*lam*norm(x)**2))
# Additional paired seeded experiments, both tall and wide, with independent LAPACK references.
rng=np.random.default_rng(20261207)
for m,n in [(2,2),(5,3),(3,5),(8,8),(12,6),(6,12)]:
 for j in range(10):
  a=np.ascontiguousarray(rng.normal(size=(m,n)));u,s,v,z=call_s(a);k=len(s);ref=la.svdvals(a);tol=100*max(m,n)*2**-53
  id=f'X{m}x{n}-{j}';check(id+'a','random_svd',norm(s-ref)/norm(ref),tol);check(id+'b','random_svd',norm((u*s)@v-a)/norm(a),tol);check(id+'c','random_svd',norm(u.T@u-np.eye(k)),tol);check(id+'d','random_svd',norm(v@v.T-np.eye(k)),tol);check(id+'e','random_svd',norm(a@v.T-u*s)/norm(a),tol);check(id+'f','random_svd',norm(a.T@u-v.T*s)/norm(a),tol)
  if m==n:
   a=np.ascontiguousarray((a+a.T)/2);s,q,z=call_e(a);ref=la.eigvalsh(a);check(id+'g','random_eigen',norm(s-ref)/norm(ref),tol);check(id+'h','random_eigen',norm(a@q-q*s)/norm(a),tol);check(id+'i','random_eigen',norm(q.T@q-np.eye(n)),tol)
# Additional exact rank-deficient integer products; numerical rank is explicit.
for m,n,r0 in [(5,3,1),(3,5,1),(6,4,2),(4,6,2),(8,8,3),(7,5,3)]:
 for j in range(4):
  a=np.ascontiguousarray((rng.integers(-3,4,size=(m,r0))@rng.integers(-3,4,size=(r0,n))).astype(float));u,s,v,z=call_s(a);k=len(s);ref=la.svdvals(a);tol=100*max(m,n)*2**-53;pol=Policy(0,1e-12);rankinfo=Rank();assert rank(vec(s),pol,c.byref(rankinfo))==0
  id=f'D{m}x{n}-{j}';expect=int(np.count_nonzero(ref>1e-12*ref[0]));check(id+'a','deficient',abs(rankinfo.rank-expect),0);check(id+'b','deficient',norm((u*s)@v-a)/max(norm(a),1),tol);check(id+'c','deficient',norm(u.T@u-np.eye(k)),tol);check(id+'d','deficient',norm(v@v.T-np.eye(k)),tol)
  g=np.empty((n,m));assert pinv(mat(u),vec(s),mat(v),pol,mat(g),work(m,n))==0
  check(id+'e','deficient',norm(a@g@a-a)/max(norm(a),1),tol);check(id+'f','deficient',norm(g@a@g-g)/max(norm(g),1),tol)
  check(id+'g','deficient',norm(g-la.pinv(a,rtol=1e-12))/max(norm(g),1),tol)
  pref=la.pinv(a,rtol=1e-12); prng=np.random.default_rng(20261208+100*m+10*n+j)
  for sp,d in [(0,m),(1,n),(2,m),(3,n)]:
   o=np.empty((d,d));assert basis(mat(u),vec(s),mat(v),pol,sp,mat(o),work(m,n))==0
   h=expect if sp<2 else d-expect;assert np.all(o[:,h:]==0);active=o[:,:h];check(id+f'-basis{sp}','deficient',norm(active.T@active-np.eye(h)),tol)
   pr=a@pref if sp in (0,2) else pref@a
   if sp>=2:pr=np.eye(d)-pr
   check(id+f'-basisprojector{sp}','deficient',norm(active@active.T-pr),tol)
   b0=np.ascontiguousarray(prng.normal(size=(d,2))); y0=np.empty((d,2));assert project(mat(u),vec(s),mat(v),pol,sp,mat(b0),mat(y0),work(m,n,2))==0
   check(id+f'-projection{sp}','deficient',norm(y0-pr@b0)/max(norm(b0),1),tol)
   if sp==2:check(id+'-leftnull','deficient',norm(a.T@active)/max(norm(a),1),tol)
   if sp==3:check(id+'-rightnull','deficient',norm(a@active)/max(norm(a),1),tol)
# Controlled noise sweep: fixed grid, no automatic parameter selection.
a=np.diag([1.,.01,.0001]);u,s,v,z=call_s(a);study=[]
for j,noise in enumerate([0,1e-5,-1e-5,1e-4,-1e-4,1e-3,-1e-3,1e-2,-1e-2]):
 b=np.diag(a)+np.array([0.,0.,noise]);truth=np.ones(3)
 for method,lam in [('full',0.),('tsvd',0.)]+[('tikhonov',l) for l in [1e-5,1e-4,1e-3,1e-2,1e-1,1.]]:
  if method=='full': x=solve(u,s,v,b,Policy(0,0)).ravel();ref=b/s
  elif method=='tsvd': x=solve(u,s,v,b,Policy(1e-3,0)).ravel();ref=np.where(s>1e-3,b/s,0)
  else:
   x=solve(u,s,v,b,Policy(0,0),lam).ravel();ref=np.array([float(Fraction(float(si))*Fraction(float(bi))/(Fraction(float(si))**2+Fraction(float(lam))**2)) for si,bi in zip(s,b)])
  check(f'NS{j}-{method}-{lam:g}','noise_sweep',norm(x-ref)/max(1.,norm(ref)),1e-12)
  study.append(dict(noise=noise,method=method,lambda_=lam,forward_error=norm(x-truth),residual=norm(a@x-b),solution_norm=norm(x)))
out=pathlib.Path(sys.argv[2]);out.mkdir(parents=True,exist_ok=True)
for name,data in [('spectral_comparison.csv',rows),('regularizacion_C.csv',regrows),('regularizacion_ruido_C.csv',study)]:
 with (out/name).open('w',newline='') as f:w=csv.DictWriter(f,fieldnames=list(data[0]));w.writeheader();w.writerows(data)
print('C historical applicable:',sum(r['status']=='PASS' for r in rows[:88]),'/88; C additional:',sum(r['status']=='PASS' for r in rows[88:]),'/',len(rows)-88)
assert all(r['status']=='PASS' for r in rows),[r for r in rows if r['status']!='PASS']
