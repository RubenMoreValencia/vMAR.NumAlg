"""vMAR.NumAlg: C23 engine consumer; no mathematical fallback."""
from __future__ import annotations
import ctypes as ct
import os
from pathlib import Path
import operator
from ._ops import OPERATIONS

__version__ = '1.3.0'
ABI_V1 = 10000
STATUS = ('OK','ERR_ARGUMENT','ERR_DIMENSION','ERR_CAPACITY','ERR_ALIAS','ERR_WORKSPACE',
          'ERR_NONFINITE','ERR_RANGE','ERR_ENV','ERR_ZERO_PIVOT','ERR_NOT_SYMMETRIC',
          'ERR_NOT_POSDEF','ERR_RANK_POLICY','ERR_NUMERICAL','ERR_NO_CONVERGENCE',
          'ERR_ALLOC','ERR_LIMIT')
SPACES = {'column':0,'row':1,'left_null':2,'right_null':3}
class NumAlgError(RuntimeError):
    def __init__(self, code, operation):
        self.code, self.operation = code, operation
        super().__init__(f'{operation}: {STATUS[code] if 0 <= code < len(STATUS) else code}')

def _int32(x):
    if isinstance(x,bool): raise TypeError('integer required, not bool')
    x=operator.index(x)
    if not -2**31 <= x < 2**31: raise ValueError('outside int32')
    return x

def _vec(x):
    if isinstance(x,(str,bytes)): raise TypeError('numeric vector required')
    v=[float(t) for t in x]
    if not v: raise ValueError('empty vector')
    return v

def _matrix(a):
    if isinstance(a,(str,bytes)): raise TypeError('matrix required')
    a=[_vec(r) for r in a]
    if not a or any(len(r)!=len(a[0]) for r in a): raise ValueError('positive rectangular matrix required')
    m,n=len(a),len(a[0]); return m,n,[x for r in a for x in r]

def _rhs(b):
    b=list(b)
    if not b: raise ValueError('empty RHS')
    if hasattr(b[0],'__iter__') and not isinstance(b[0],(str,bytes)): return _matrix(b)
    return _matrix([[x] for x in b])

def _reshape(x,m,n): return [list(x[i*n:(i+1)*n]) for i in range(m)]
def _shape(got,expected):
    if got!=expected: raise ValueError(f'shape {got} != {expected}')

def _quality(x):
    d=dict(zip(('eta_inf','berr','rcond_inf','available','warnings','iterations'),x))
    for k in ('available','warnings','iterations'): d[k]=int(d[k])
    return d

def _spectral_quality(x):
    d=dict(zip(('sweeps','reconstruction','orthogonality_left','orthogonality_right','residual_left','residual_right','available','warnings'),x))
    for k in ('sweeps','available','warnings'): d[k]=int(d[k])
    return d

def _rank_info(x): return {'rank':int(x[0]),'threshold':x[1]}
def _space(x): return SPACES[x] if isinstance(x,str) else _int32(x)
def _policy(atol,rtol): return (atol,rtol)
def _flag(x):
    if isinstance(x,bool):return int(x)
    x=_int32(x)
    if x not in (0,1):raise ValueError('flag must be 0 or 1')
    return x

from .dynamics import Dynamics
class NumAlg(Dynamics):
    """Open one explicitly selected installed shared library. No import-time load."""
    def __init__(self, library=None):
        path=library if library is not None else os.environ.get('VMAR_NUMALG_LIBRARY_PATH')
        if not path: raise ValueError('set VMAR_NUMALG_LIBRARY_PATH to the installed library file')
        self.path=Path(path).expanduser().resolve(strict=True)
        if not self.path.is_file(): raise ValueError('library must be a file')
        self._lib=ct.CDLL(str(self.path))
        ip=ct.POINTER(ct.c_int32); dp=ct.POINTER(ct.c_double)
        self._abi=self._lib.vmar_na_ffi_abi_v1; self._abi.argtypes=[ip]; self._abi.restype=None
        abi=ct.c_int32();self._abi(ct.byref(abi))
        if abi.value!=ABI_V1: raise RuntimeError(f'FFI ABI mismatch: {abi.value} != {ABI_V1}')
        self._layout=self._lib.vmar_na_ffi_layout_v1;self._layout.argtypes=[ip,ip,ip];self._layout.restype=None
        self._run=self._lib.vmar_na_ffi_run_v1;self._run.argtypes=[ip,ip]+[dp]*7+[ip];self._run.restype=None
    def differential(self):
        """Native forward-mode primitives and QR without pivoting."""
        from .differential import Differential
        return Differential(self)
    def structured(self, domain="complex"):
        """Select an explicit structured algebra over the existing real engine."""
        from .structured import Structured
        return Structured(self, domain)
    def layout(self, operation, m, n=1, p=1, space=0):
        """Return expected lengths a,b,c,d,e,params,out; no allocation of native workspace."""
        op=OPERATIONS[operation] if isinstance(operation,str) else _int32(operation)
        r=(ct.c_int32*5)(op,_int32(m),_int32(n),_int32(p),_space(space));z=(ct.c_int32*7)();s=ct.c_int32()
        self._layout(r,z,ct.byref(s))
        if s.value:raise NumAlgError(s.value,operation)
        return tuple(z)
    def raw(self, operation, m, n=1, p=1, *, a=(),b=(),c=(),d=(),e=(),params=(),space=0):
        """All 44 operations; exact packed row-major lengths as returned by layout.
        Inputs are flat vectors, output is flat; see FFI_OPERATIONS.csv for slots.
        """
        op=OPERATIONS[operation] if isinstance(operation,str) else _int32(operation)
        space=_space(space); dims=(_int32(m),_int32(n),_int32(p))
        lengths=self.layout(op,*dims,space=space)
        bufs=[]
        for name,values,length in zip(('a','b','c','d','e','params'),(a,b,c,d,e,params),lengths):
            # Check sized inputs before copying; unsized iterators are bounded to expected+1.
            if hasattr(values,'__len__') and len(values)!=length:raise ValueError(f'{operation}: {name} length must be {length}')
            buf=(ct.c_double*length)(); it=iter(values)
            for j in range(length):
                try:buf[j]=float(next(it))
                except StopIteration:raise ValueError(f'{operation}: {name} length must be {length}') from None
            try:next(it)
            except StopIteration:pass
            else:raise ValueError(f'{operation}: {name} length must be {length}')
            bufs.append(buf)
        r=(ct.c_int32*5)(op,*dims,space);z=(ct.c_int32*7)(*lengths);out=(ct.c_double*lengths[-1])();s=ct.c_int32()
        self._run(r,z,*bufs,out,ct.byref(s))
        if s.value:raise NumAlgError(s.value,operation)
        return list(out)
    def workspace_required(self,m,n):return int(self.raw('workspace_required',m,n)[0])
    def linear_workspace_required(self,m,n,p=1):return tuple(map(int,self.raw('linear_workspace_required',m,n,p)))
    def spectral_workspace_required(self,m,n,p=1):return tuple(map(int,self.raw('spectral_workspace_required',m,n,p)))
    def _vecop(self,name,x,y=None,params=()):
        x=_vec(x);y=[] if y is None else _vec(y)
        if y:_shape(len(y),len(x))
        return self.raw(name,len(x),a=x,b=y,params=params)
    def dot(self,x,y):return self._vecop('dot',x,y)[0]
    def norm_l1(self,x):return self._vecop('norm_l1',x)[0]
    def norm_l2(self,x):return self._vecop('norm_l2',x)[0]
    def norm_linf(self,x):return self._vecop('norm_linf',x)[0]
    def distance_l2(self,x,y):return self._vecop('distance_l2',x,y)[0]
    def copy_vec(self,x):return self._vecop('copy_vec',x)
    def scale_vec(self,alpha,x):return self._vecop('scale_vec',x,params=(alpha,))
    def add_vec(self,x,y):return self._vecop('add_vec',x,y)
    def sub_vec(self,x,y):return self._vecop('sub_vec',x,y)
    def axpy(self,alpha,x,y):return self._vecop('axpy',x,y,params=(alpha,))
    def _matop(self,name,A,B=None,params=()):
        m,n,a=_matrix(A);b=[]
        if B is not None:
            bm,bn,b=_matrix(B);_shape((bm,bn),(m,n))
        o=self.raw(name,m,n,a=a,b=b,params=params)
        if name=='norm_frobenius':return o[0]
        return _reshape(o,n,m) if name=='transpose' else _reshape(o,m,n)
    def norm_frobenius(self,A):return self._matop('norm_frobenius',A)
    def copy_mat(self,A):return self._matop('copy_mat',A)
    def transpose(self,A):return self._matop('transpose',A)
    def scale_mat(self,alpha,A):return self._matop('scale_mat',A,params=(alpha,))
    def add_mat(self,A,B):return self._matop('add_mat',A,B)
    def sub_mat(self,A,B):return self._matop('sub_mat',A,B)
    def outer(self,x,y):
        a,b=_vec(x),_vec(y);m,n=len(a),len(b)
        return _reshape(self.raw('outer',m,n,a=a,b=b),m,n)
    def gemv(self,A,x):
        m,n,a=_matrix(A);b=_vec(x);_shape(len(b),n)
        return self.raw('gemv',m,n,a=a,b=b)
    def gemm(self,A,B):
        m,n,a=_matrix(A);bn,p,b=_matrix(B);_shape(bn,n)
        return _reshape(self.raw('gemm',m,n,p,a=a,b=b),m,p)
    def tri_solve(self,T,B,triangle=0,unit_diagonal=False,trans=False):
        m,n,a=_matrix(T);bm,p,b=_rhs(B);_shape(bm,m)
        return _reshape(self.raw('tri_solve',m,n,p,a=a,b=b,params=(_flag(triangle),_flag(unit_diagonal),_flag(trans))),m,p)
    def lu(self,A):
        m,n,a=_matrix(A);o=self.raw('lu',m,n,a=a)
        return {'lu':_reshape(o[:m*n],m,n),'perm':[int(x) for x in o[m*n:]]}
    def lu_solve(self,factor,B):
        m,n,a=_matrix(factor['lu']);bm,p,b=_rhs(B);_shape(bm,m)
        return _reshape(self.raw('lu_solve',m,n,p,a=a,b=factor['perm'],c=b),m,p)
    def solve(self,A,B):return self.lu_solve(self.lu(A),B)
    def qrcp(self,A):
        m,n,a=_matrix(A);k=min(m,n);o=self.raw('qrcp',m,n,a=a)
        return {'qr':_reshape(o[:m*n],m,n),'tau':o[m*n:m*n+k],'perm':[int(x) for x in o[m*n+k:]]}
    def qr_form_q(self,factor):
        m,n,a=_matrix(factor['qr']);k=min(m,n)
        return _reshape(self.raw('qr_form_q',m,n,a=a,b=factor['tau']),m,k)
    def qr_rank(self,factor,atol=0,rtol=1e-14):
        m,n,a=_matrix(factor['qr']);return _rank_info(self.raw('qr_rank',m,n,a=a,params=_policy(atol,rtol)))
    def cholesky(self,A):return self._matop('cholesky',A)
    def cholesky_solve(self,L,B):
        m,n,a=_matrix(L);bm,p,b=_rhs(B);_shape(bm,m)
        return _reshape(self.raw('cholesky_solve',m,n,p,a=a,b=b),m,p)
    def qr_lstsq(self,factor,B,atol=0,rtol=1e-14):
        m,n,a=_matrix(factor['qr']);bm,p,b=_rhs(B);_shape(bm,m)
        return _reshape(self.raw('qr_lstsq',m,n,p,a=a,b=factor['tau'],c=factor['perm'],d=b,params=_policy(atol,rtol)),n,p)
    def qr_project(self,factor,B,atol=0,rtol=1e-14):
        m,n,a=_matrix(factor['qr']);bm,p,b=_rhs(B);_shape(bm,m)
        return _reshape(self.raw('qr_project',m,n,p,a=a,b=factor['tau'],c=b,params=_policy(atol,rtol)),m,p)
    def lu_logdet(self,factor):
        m,n,a=_matrix(factor['lu']);o=self.raw('lu_logdet',m,n,a=a,b=factor['perm']);return {'sign':int(o[0]),'logabs':o[1]}
    def lu_rcond_inf(self,A,factor):
        m,n,a=_matrix(A);fm,fn,b=_matrix(factor['lu']);_shape((fm,fn),(m,n))
        return self.raw('lu_rcond_inf',m,n,a=a,b=b,c=factor['perm'])[0]
    def solution_quality(self,A,x,b):
        m,n,a=_matrix(A);return _quality(self.raw('solution_quality',m,n,a=a,b=_vec(x),c=_vec(b)))
    def lu_refine(self,A,factor,b,initial,eta_target=0,rcond_warn=0,max_iterations=8):
        m,n,a=_matrix(A);fm,fn,f=_matrix(factor['lu']);_shape((fm,fn),(m,n));o=self.raw('lu_refine',m,n,a=a,b=f,c=factor['perm'],d=_vec(b),e=_vec(initial),params=(eta_target,rcond_warn,_int32(max_iterations)))
        return {'x':o[:m],'quality':_quality(o[m:])}
    def eigh(self,A,rotation_rtol=8*2**-53,max_sweeps=100):
        m,n,a=_matrix(A);o=self.raw('eigh',m,n,a=a,params=(rotation_rtol,_int32(max_sweeps)))
        return {'values':o[:m],'q':_reshape(o[m:m+m*n],m,n),'quality':_spectral_quality(o[m+m*n:])}
    def svd(self,A,rotation_rtol=8*2**-53,max_sweeps=100):
        m,n,a=_matrix(A);k=min(m,n);o=self.raw('svd',m,n,a=a,params=(rotation_rtol,_int32(max_sweeps)))
        return {'u':_reshape(o[:m*k],m,k),'sigma':o[m*k:m*k+k],'vt':_reshape(o[m*k+k:m*k+k+k*n],k,n),'quality':_spectral_quality(o[m*k+k+k*n:])}
    def rank(self,sigma,atol=0,rtol=1e-14):
        s=_vec(sigma);return _rank_info(self.raw('rank',len(s),a=s,params=_policy(atol,rtol)))
    def _svdf(self,f):
        m,k,u=_matrix(f['u']);kv,n,vt=_matrix(f['vt']);s=_vec(f['sigma']);_shape((k,kv,len(s)),(min(m,n),)*3)
        return m,n,u,s,vt
    def pinv(self,factor,atol=0,rtol=1e-14):
        m,n,u,s,v=self._svdf(factor);return _reshape(self.raw('pinv',m,n,a=u,b=s,c=v,params=_policy(atol,rtol)),n,m)
    def lstsq(self,factor,B,atol=0,rtol=1e-14):
        m,n,u,s,v=self._svdf(factor);bm,p,b=_rhs(B);_shape(bm,m)
        return _reshape(self.raw('lstsq',m,n,p,a=u,b=s,c=v,d=b,params=_policy(atol,rtol)),n,p)
    def project(self,factor,B,space='column',atol=0,rtol=1e-14):
        m,n,u,s,v=self._svdf(factor);h=m if _space(space) in (0,2) else n;bm,p,b=_rhs(B);_shape(bm,h)
        return _reshape(self.raw('project',m,n,p,a=u,b=s,c=v,d=b,params=_policy(atol,rtol),space=space),h,p)
    def basis(self,factor,space='column',atol=0,rtol=1e-14):
        m,n,u,s,v=self._svdf(factor);h=m if _space(space) in (0,2) else n
        return _reshape(self.raw('basis',m,n,a=u,b=s,c=v,params=_policy(atol,rtol),space=space),h,h)
    def tikhonov(self,factor,B,lambda_):
        m,n,u,s,v=self._svdf(factor);bm,p,b=_rhs(B);_shape(bm,m)
        return _reshape(self.raw('tikhonov',m,n,p,a=u,b=s,c=v,d=b,params=(lambda_,)),n,p)
