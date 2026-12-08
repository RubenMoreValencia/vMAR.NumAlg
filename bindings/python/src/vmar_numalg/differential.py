"""Native NA-AD-01 consumer. Plane 0 = value; planes 1..k = tangents.
No numerical fallback; the extension is discovered only when requested.
"""
import ctypes as ct
from . import NumAlgError, _int32, _matrix, _shape, _reshape

_OP={'add':1,'sub':2,'conjugate':3,'gemm':4,'divide':5,'solve_dual':6,'unary':7,'binary':8,'qr':9,'gemm_dual':10}
_UNARY={v:i+1 for i,v in enumerate(('exp','log','sqrt','pow_int','sin','cos','tan','tanh','sigmoid','neg'))}
_BINARY={v:i+1 for i,v in enumerate(('add','sub','mul','div','atan2'))}

class Differential:
    def __init__(self,motor):
        self.motor=motor
        ip=ct.POINTER(ct.c_int32); dp=ct.POINTER(ct.c_double)
        try:
            abi=motor._lib.vmar_na_ad_ffi_abi
            self._layout=motor._lib.vmar_na_ad_ffi_layout
            self._run=motor._lib.vmar_na_ad_ffi_run
        except AttributeError as e: raise RuntimeError('NA-AD-01 requires NumAlg 1.2.0 native extension') from e
        abi.argtypes=[ip];abi.restype=None;v=ct.c_int32();abi(ct.byref(v))
        if v.value!=10000:raise RuntimeError('incompatible NA-AD-01 ABI')
        self._layout.argtypes=[ip,ip,dp,ip];self._layout.restype=None
        self._run.argtypes=[ip,ip,dp,dp,dp,ip];self._run.restype=None
    def _request(self,op,m,n=1,p=1,context=0,k=1):
        return (ct.c_int32*6)(*map(_int32,(_OP[op],m,n,p,context,k)))
    def _plan(self,r):
        sizes=(ct.c_int32*3)();resource=(ct.c_double*3)();st=ct.c_int32()
        self._layout(r,sizes,resource,ct.byref(st))
        if st.value:raise NumAlgError(st.value,'ad_layout')
        return sizes,resource
    def layout(self,op,m,n=1,p=1,context=0,k=1):
        sizes,resources=self._plan(self._request(op,m,n,p,context,k))
        return dict(zip(('a','b','out','workspace_doubles','workspace_indices','ffi_bytes'),[*sizes,*map(int,resources)]))
    def raw(self,op,m,n=1,p=1,context=0,k=1,*,a,b=()):
        r=self._request(op,m,n,p,context,k); sizes,_=self._plan(r)
        if len(a)!=sizes[0] or len(b)!=sizes[1]:raise ValueError('NA-AD-01: packed length mismatch')
        aa=(ct.c_double*sizes[0])(*a);bb=(ct.c_double*sizes[1])(*b) if sizes[1] else None
        out=(ct.c_double*sizes[2])();st=ct.c_int32();self._run(r,sizes,aa,bb,out,ct.byref(st))
        if st.value:raise NumAlgError(st.value,op)
        return list(out)
    def unary(self,op,values,tangents,*,exponent=1):
        v=list(values);k=len(tangents);m=len(v)
        self.layout('unary',m,p=exponent,context=_UNARY[op],k=k)
        if any(len(t)!=m for t in tangents):raise ValueError('tangent shape mismatch')
        out=self.raw('unary',m,p=exponent,context=_UNARY[op],k=k,a=v+[x for t in tangents for x in t])
        return out[:m],_reshape(out[m:],k,m)
    def binary(self,op,values,tangents,other,other_tangents):
        v=list(values);w=list(other);m=len(v);k=len(tangents)
        self.layout('binary',m,context=_BINARY[op],k=k)
        if len(w)!=m or len(other_tangents)!=k or any(len(t)!=m for t in [*tangents,*other_tangents]):raise ValueError('tangent shape mismatch')
        out=self.raw('binary',m,context=_BINARY[op],k=k,a=v+[x for t in tangents for x in t],b=w+[x for t in other_tangents for x in t])
        return out[:m],_reshape(out[m:],k,m)
    def _planes(self,A,T):
        m,n,a=_matrix(A); flat=list(a)
        for t in T:
            u,v,z=_matrix(t);_shape((u,v),(m,n));flat.extend(z)
        return m,n,flat
    def _matrix_operation(self,op,A,At,B,Bt):
        m,n=len(A),len(A[0]);p=len(B[0]);k=len(At)
        if len(B)!=n or len(Bt)!=k:raise ValueError('incompatible planes')
        self.layout(op,m,n,p,k=k)
        _,_,a=self._planes(A,At);_,_,b=self._planes(B,Bt)
        out=self.raw(op,m,n,p,k=k,a=a,b=b);return [_reshape(out[i*m*p:(i+1)*m*p],m,p) for i in range(k+1)]
    def gemm(self,A,At,B,Bt):return self._matrix_operation('gemm_dual',A,At,B,Bt)
    def solve(self,A,At,B,Bt):return self._matrix_operation('solve_dual',A,At,B,Bt)
    def qr(self,A,diagnostics=False):
        m,n=len(A),len(A[0]);q=min(m,n);self.layout('qr',m,n);_,_,a=_matrix(A)
        z=self.raw('qr',m,n,a=a);Q=_reshape(z[:m*q],m,q);R=_reshape(z[m*q:],q,n)
        ans={'Q':Q,'R':R,'diagonal':[R[i][i] for i in range(q)]}
        if diagnostics:
            na=self.motor;norm=na.norm_frobenius(A);res=na.norm_frobenius(na.sub_mat(A,na.gemm(Q,R)))
            ident=[[float(i==j) for j in range(q)] for i in range(q)]
            ans['quality']={'reconstruction':res/norm if norm else res,'orthogonality':na.norm_frobenius(na.sub_mat(na.gemm(na.transpose(Q),Q),ident))}
        return ans
