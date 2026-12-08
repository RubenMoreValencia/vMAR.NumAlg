"""Structured real representations; all linear algebra calls NumAlg FFI v1."""
from dataclasses import dataclass
import math

_DOMAINS = {'complex': -1, 'dual': 0, 'split': 1}

def _mat(x):
    rows = tuple(tuple(float(v) for v in row) for row in x)
    if not rows or not rows[0] or any(len(r) != len(rows[0]) for r in rows):
        raise ValueError('positive rectangular matrix required')
    if any(not math.isfinite(v) for r in rows for v in r):
        raise ValueError('finite components required')
    return rows

@dataclass(frozen=True)
class PairMatrix:
    domain: str
    real: tuple
    imag: tuple
    def __post_init__(self):
        if self.domain not in _DOMAINS: raise ValueError('unknown algebra')
        a,b = _mat(self.real),_mat(self.imag)
        if (len(a),len(a[0])) != (len(b),len(b[0])): raise ValueError('component shape mismatch')
        object.__setattr__(self,'real',a); object.__setattr__(self,'imag',b)
    @property
    def shape(self): return len(self.real),len(self.real[0])
    def as_complex(self):
        if self.domain != 'complex': raise ValueError('not the complex field')
        return [[complex(a,b) for a,b in zip(x,y)] for x,y in zip(self.real,self.imag)]

@dataclass(frozen=True)
class Structured:
    """Explicit context, no automatic domain coercion or solver fallback."""
    motor: object
    domain: str = 'complex'
    def __post_init__(self):
        if self.domain not in _DOMAINS: raise ValueError('unknown algebra')
    @property
    def s(self): return _DOMAINS[self.domain]
    def pair(self, real, imag): return PairMatrix(self.domain,real,imag)
    def cartesian(self, A):
        self._complex()
        rows=[[complex(v) for v in row] for row in A]
        return self.pair([[z.real for z in r] for r in rows],[[z.imag for z in r] for r in rows])
    def _check(self,A):
        if not isinstance(A,PairMatrix) or A.domain != self.domain: raise ValueError('algebra context mismatch')
        return A
    def _complex(self):
        if self.domain!='complex': raise ValueError('operation requires the complex field')
    def stack(self,A):
        self._check(A); return A.real+A.imag
    def _unstack(self,M):
        n=len(M)//2
        if n==0 or len(M)!=2*n: raise ValueError('invalid stacked result')
        return self.pair(M[:n],M[n:])
    def embed(self,A):
        self._check(A)
        return [list(a)+[self.s*v for v in b] for a,b in zip(A.real,A.imag)] + [list(b)+list(a) for a,b in zip(A.real,A.imag)]
    def _packed(self,A):
        self._check(A); return [v for part in (A.real,A.imag) for row in part for v in row]
    def _result(self,z,m,n):
        return self.pair([z[i*n:(i+1)*n] for i in range(m)],[z[m*n+i*n:m*n+(i+1)*n] for i in range(m)])
    def _native(self,op,A,B=None):
        m,n=self._check(A).shape
        if B is not None and self._check(B).shape!=A.shape:raise ValueError('shape mismatch')
        ad=self.motor.differential();ad.layout(op,m,n,context=self.s)
        z=ad.raw(op,m,n,context=self.s,a=self._packed(A),b=self._packed(B) if B is not None else ())
        return self._result(z,m,n)
    def add(self,A,B):return self._native('add',A,B)
    def sub(self,A,B):return self._native('sub',A,B)
    def conjugate(self,A):return self._native('conjugate',A)
    def divide(self,A,B):return self._native('divide',A,B)
    def adjoint(self,A):
        self._complex(); C=self.conjugate(A)
        return self.pair(self.motor.transpose(C.real),self.motor.transpose(C.imag))
    def gemm_blocks(self,A,B):
        m,n=self._check(A).shape; k,p=self._check(B).shape
        if n!=k: raise ValueError('matrix shape mismatch')
        self.motor.layout('gemm',2*m,2*n,p)
        return self._unstack(self.motor.gemm(self.embed(A),self.stack(B)))
    def solve_blocks(self,A,B):
        m,n=self._check(A).shape; k,p=self._check(B).shape
        if m!=n or k!=m: raise ValueError('square system and matching RHS required')
        self.motor.layout('lu',2*m,2*n);self.motor.layout('lu_solve',2*m,2*n,p)
        return self._unstack(self.motor.solve(self.embed(A),self.stack(B)))
    def gemm(self,A,B):
        m,n=self._check(A).shape;k,p=self._check(B).shape
        if n!=k:raise ValueError('matrix shape mismatch')
        ad=self.motor.differential();ad.layout('gemm',m,n,p,context=self.s)
        return self._result(ad.raw('gemm',m,n,p,context=self.s,a=self._packed(A),b=self._packed(B)),m,p)
    def solve(self,A,B):
        if self.domain!='dual':return self.solve_blocks(A,B)
        m,n=self._check(A).shape;k,p=self._check(B).shape
        if m!=n or k!=m:raise ValueError('square system and matching RHS required')
        ad=self.motor.differential();ad.layout('solve_dual',m,n,p)
        return self._result(ad.raw('solve_dual',m,n,p,a=self._packed(A),b=self._packed(B)),m,p)
    def dot(self,A,B):
        """Hermitian product of flattened components; one exact reduction per part."""
        self._complex();self._check(A);self._check(B)
        if A.shape!=B.shape: raise ValueError('shape mismatch')
        a,b,c,d=([v for r in X for v in r] for X in (A.real,A.imag,B.real,B.imag))
        return complex(self.motor.dot(a+b,c+d),self.motor.dot(a+[-v for v in b],d+c))
    def norm(self,A):
        self._complex();return self.motor.norm_frobenius(self.stack(A))
    def from_polar(self,r,theta):
        self._complex();r=float(r);theta=float(theta)
        if not math.isfinite(r) or r<0 or not math.isfinite(theta): raise ValueError('finite r>=0 and finite radian phase required')
        if r==0: return self.pair([[0.]],[[0.]])
        x,y=self.motor.scale_vec(r,[math.cos(theta),math.sin(theta)])
        return self.pair([[x]],[[y]])
    def to_polar(self,A):
        self._complex();self._check(A)
        if A.shape!=(1,1): raise ValueError('scalar required')
        a,b=A.real[0][0],A.imag[0][0]; r=self.norm(A)
        t=0. if r==0 else math.atan2(b,a)
        return r, math.pi if t==-math.pi else t
    def _svd(self,A,**cfg):
        self._complex();m,n=self._check(A).shape
        self.motor.layout('svd',2*m,2*n)
        return self.motor.svd(self.embed(A),**cfg)
    def _rank(self,f,atol,rtol,pair_rtol):
        if not math.isfinite(pair_rtol) or not 0<=pair_rtol<1: raise ValueError('invalid pair tolerance')
        s=f['sigma']; info=self.motor.rank(s,atol,rtol); r=info['rank']
        if len(s)%2 or r%2: raise ValueError('rank threshold splits a singular pair')
        for i in range(0,r,2):
            if s[i] and (s[i]-s[i+1])/s[i]>pair_rtol: raise ValueError('unresolved retained singular pair')
        return {'rank':r//2,'real_rank':r,'threshold':info['threshold'],'pairs':list(zip(s[::2],s[1::2])),'quality_real':f['quality']}
    def rank(self,A,atol=0,rtol=1e-14,pair_rtol=1e-10,**cfg):
        return self._rank(self._svd(A,**cfg),atol,rtol,pair_rtol)
    def lstsq(self,A,B,atol=0,rtol=1e-14,pair_rtol=1e-10,**cfg):
        self._check(A);self._check(B)
        if A.shape[0]!=B.shape[0]: raise ValueError('RHS shape mismatch')
        f=self._svd(A,**cfg);self._rank(f,atol,rtol,pair_rtol)
        return self._unstack(self.motor.lstsq(f,self.stack(B),atol,rtol))
    def pinv(self,A,atol=0,rtol=1e-14,pair_rtol=1e-10,**cfg):
        m,n=self._check(A).shape
        self._complex(); self.motor.layout('lstsq',2*m,2*n,m)
        return self.lstsq(A,self.pair([[float(i==j) for j in range(m)] for i in range(m)],[[0.]*m for _ in range(m)]),atol,rtol,pair_rtol,**cfg)
    def tikhonov(self,A,B,lambda_,**cfg):
        self._check(A);self._check(B)
        if A.shape[0]!=B.shape[0]: raise ValueError('RHS shape mismatch')
        return self._unstack(self.motor.tikhonov(self._svd(A,**cfg),self.stack(B),lambda_))
    def eigh_values(self,A,pair_rtol=1e-10,**cfg):
        self._complex();m,n=self._check(A).shape
        if m!=n or any(A.real[i][j]!=A.real[j][i] or A.imag[i][j]!=-A.imag[j][i] for i in range(n) for j in range(n)):
            raise ValueError('exact Hermitian structure required')
        if not math.isfinite(pair_rtol) or not 0<=pair_rtol<1: raise ValueError('invalid pair tolerance')
        self.motor.layout('eigh',2*n,2*n)
        f=self.motor.eigh(self.embed(A),**cfg); s=f['values']; scale=max(map(abs,s)); pairs=list(zip(s[::2],s[1::2]))
        if scale and any(abs(a/scale-b/scale)>pair_rtol for a,b in pairs): raise ValueError('unresolved Hermitian eigenvalue pair')
        return {'values':[self.motor.dot([a,b],[.5,.5]) for a,b in pairs],'pairs':pairs,'quality_real':f['quality']}
