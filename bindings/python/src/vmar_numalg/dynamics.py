"""Independent ABI extension. Only packing, shape checks and decoding."""
import ctypes as ct

class Dynamics:
    def _dynamic(self, op, arrays, budget):
        from . import _matrix, _shape, _int32, _reshape, NumAlgError
        blocks = [_matrix(x) for x in arrays]
        n = blocks[0][0]
        m = blocks[1][1] if op in (3,4,7,8) else n
        shapes = [(n,n)]
        if op in (3,4): shapes += [(m,m),(n,m)]
        if op in (5,6): shapes += [(n,n)]
        if op in (7,8): shapes += [(n,m),(n,n),(m,m)]
        for block,shape in zip(blocks,shapes):
            _shape(block[:2],shape)
        data = [v for block in blocks for v in block[2]]
        d = n*n
        length = (2*d+2*n if op==1 else d+n*m if op>=7 else n*m)+6
        request = (ct.c_int32*7)(*map(_int32,(10000,op,n,m,budget,len(data),length)))
        y = (ct.c_double*length)()
        status = ct.c_int32()
        run = self._lib.vmar_nah_ffi_v1
        run.argtypes = [ct.POINTER(t) for t in (ct.c_int32,ct.c_double,ct.c_double,ct.c_int32)]
        run.restype = None
        run(request,(ct.c_double*len(data))(*data),y,ct.byref(status))
        if status.value: raise NumAlgError(status.value,'NA-H'+str(op))
        result = {'quality':dict(zip(('iterations','squarings','residual','orthogonality',
                                     'pivot_ratio','margin'),y[-6:]))}
        if op==1:
            result.update(Q=_reshape(y[:d],n,n),T=_reshape(y[d:2*d],n,n),
                          wr=y[2*d:2*d+n],wi=y[2*d+n:-6])
        elif op>=7:
            result.update(X=_reshape(y[:d],n,n),K=_reshape(y[d:-6],m,n))
        else:
            result['X']=_reshape(y[:-6],n,m)
        return result

    def schur(self,a,budget=4096): return self._dynamic(1,[a],budget)
    def expm(self,a): return self._dynamic(2,[a],1)
    def sylvester(self,a,b,c,*,discrete=False,budget=4096):
        return self._dynamic(4 if discrete else 3,[a,b,c],budget)
    def lyapunov(self,a,c,*,discrete=False,budget=4096):
        return self._dynamic(6 if discrete else 5,[a,c],budget)
    def care(self,a,b,q,r,budget=4096): return self._dynamic(7,[a,b,q,r],budget)
    def dare(self,a,b,q,r,budget=4096): return self._dynamic(8,[a,b,q,r],budget)
