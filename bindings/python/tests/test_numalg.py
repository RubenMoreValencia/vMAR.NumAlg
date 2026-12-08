import unittest, math, struct, tempfile, pathlib
from vmar_numalg import NumAlg, NumAlgError, OPERATIONS

def flatten(x):return [v for r in x for v in r]
def transpose(a):return [list(r) for r in zip(*a)]
def matmul(a,b):return [[sum(x*y for x,y in zip(row,col)) for col in zip(*b)] for row in a]
class NumAlgTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):cls.na=NumAlg()
    def close(self,a,b,tol=1e-12):
        if isinstance(a,(list,tuple)):
            self.assertEqual(len(a),len(b))
            for x,y in zip(a,b):self.close(x,y,tol)
        else:self.assertTrue(math.isclose(a,b,rel_tol=tol,abs_tol=tol),(a,b))
    def test_catalogue(self):
        self.assertEqual(len(OPERATIONS),44);self.assertEqual(set(OPERATIONS.values()),set(range(1,45)))
        self.assertTrue(all(callable(getattr(self.na,s,None)) for s in OPERATIONS))
    def test_workspace_required(self):self.assertEqual(self.na.workspace_required(2,3),6)
    def test_dot(self):self.assertEqual(self.na.dot([1e16,1,-1e16],[1,1,1]),1)
    def test_norm_l1(self):self.assertEqual(self.na.norm_l1([-3,4]),7)
    def test_norm_l2(self):self.assertEqual(self.na.norm_l2([3,4]),5)
    def test_norm_linf(self):self.assertEqual(self.na.norm_linf([-3,4]),4)
    def test_distance_l2(self):self.assertEqual(self.na.distance_l2([1,2],[4,6]),5)
    def test_copy_vec(self):self.assertEqual(struct.pack('>d',self.na.copy_vec([-0.0,2])[0]),struct.pack('>d',-0.0))
    def test_scale_vec(self):self.assertEqual(self.na.scale_vec(2,[3,-4]),[6,-8])
    def test_add_vec(self):self.assertEqual(self.na.add_vec([3,-4],[1,2]),[4,-2])
    def test_sub_vec(self):self.assertEqual(self.na.sub_vec([3,-4],[1,2]),[2,-6])
    def test_axpy(self):self.assertEqual(self.na.axpy(2,[3,-4],[1,2]),[7,-6])
    def test_norm_frobenius(self):self.close(self.na.norm_frobenius([[1,2,3],[4,5,6]]),math.sqrt(91))
    def test_copy_mat(self):self.assertEqual(self.na.copy_mat([[1,2,3],[4,5,6]]),[[1,2,3],[4,5,6]])
    def test_transpose(self):self.assertEqual(self.na.transpose([[1,2,3],[4,5,6]]),[[1,4],[2,5],[3,6]])
    def test_scale_mat(self):self.assertEqual(self.na.scale_mat(2,[[1,2],[3,4]]),[[2,4],[6,8]])
    def test_add_mat(self):self.assertEqual(self.na.add_mat([[1,2]],[[3,4]]),[[4,6]])
    def test_sub_mat(self):self.assertEqual(self.na.sub_mat([[1,2]],[[3,4]]),[[-2,-2]])
    def test_outer(self):self.assertEqual(self.na.outer([1,2],[3,4,5]),[[3,4,5],[6,8,10]])
    def test_gemv(self):self.assertEqual(self.na.gemv([[1,2,3],[4,5,6]],[2,0,-1]),[-1,2])
    def test_gemm(self):self.assertEqual(self.na.gemm([[1,2,3],[4,5,6]],[[1,2],[0,1],[-1,0]]),[[-2,4],[-2,13]])
    def test_linear_workspace_required(self):
        m,n,p=2,3,2;self.assertEqual(self.na.linear_workspace_required(m,n,p),(8*m*n+8*n*p+8*m*p+16*(m+n+p)+64,4*(m+n+p)+16))
    def test_tri_solve(self):self.close(self.na.tri_solve([[2,math.nan],[1,3]],[[4,6],[8,9]]),[[2,3],[2,2]])
    def test_lu(self):self.assertEqual(self.na.lu([[0,2],[1,3]]),{'lu':[[1,3],[0,2]],'perm':[1,0]})
    def test_lu_solve(self):self.close(self.na.lu_solve(self.na.lu([[0,2],[1,3]]),[4,7]),[[1],[2]])
    def test_solve(self):self.close(self.na.solve([[4,1],[1,3]],[7,-1]),[[2],[-1]])
    def test_qrcp(self):
        a=[[1,0],[1,1],[1,2]];f=self.na.qrcp(a);q=self.na.qr_form_q(f);r=[[f['qr'][i][j] if i<=j else 0 for j in range(2)] for i in range(2)]
        self.close(matmul(q,r),[[row[j] for j in f['perm']] for row in a])
    def test_qr_form_q(self):
        q=self.na.qr_form_q(self.na.qrcp([[1,0],[1,1],[1,2]]));self.close(matmul(transpose(q),q),[[1,0],[0,1]])
    def test_qr_rank(self):self.assertEqual(self.na.qr_rank(self.na.qrcp([[2,0],[0,1e-16]]))['rank'],1)
    def test_cholesky(self):
        a=[[4,2],[2,3]];l=self.na.cholesky(a);self.close(matmul(l,transpose(l)),a)
    def test_cholesky_solve(self):self.close(self.na.cholesky_solve(self.na.cholesky([[4,2],[2,3]]),[8,8]),[[1],[2]])
    def test_qr_lstsq(self):self.close(self.na.qr_lstsq(self.na.qrcp([[1,0],[1,1],[1,2]]),[1,2,2]),[[7/6],[.5]])
    def test_qr_project(self):self.close(self.na.qr_project(self.na.qrcp([[1,0],[1,1],[1,2]]),[1,2,2]),[[7/6],[5/3],[13/6]])
    def test_lu_logdet(self):
        z=self.na.lu_logdet(self.na.lu([[0,2],[1,3]]));self.assertEqual(z['sign'],-1);self.close(z['logabs'],math.log(2))
    def test_lu_rcond_inf(self):
        a=[[1,0],[0,1e-6]];self.close(self.na.lu_rcond_inf(a,self.na.lu(a)),1e-6)
    def test_solution_quality(self):
        q=self.na.solution_quality([[float.fromhex('0x1p-1074')]],[.5],[0]);self.assertEqual((q['eta_inf'],q['berr'],q['available']),(1,1,3))
    def test_lu_refine(self):
        a=[[4,1],[1,3]];z=self.na.lu_refine(a,self.na.lu(a),[6,7],[0,0]);self.close(z['x'],[1,2]);self.assertEqual(z['quality']['eta_inf'],0)
    def test_spectral_workspace_required(self):
        m,n,p=2,3,2;self.assertEqual(self.na.spectral_workspace_required(m,n,p),(16*(m*m+n*n+m*n+m*p+n*p)+64*(m+n+p)+128,8*(m+n+p)+32))
    def test_eigh(self):
        e=self.na.eigh([[4,3],[3,10]]);self.close(e['values'],[7-3*math.sqrt(2),7+3*math.sqrt(2)]);self.assertEqual(e['quality']['available'],88)
    def test_svd(self):
        a=[[1,2],[2,4],[3,6]];f=self.na.svd(a);self.close(f['sigma'],[math.sqrt(70),0]);self.close(matmul([[v*s for v,s in zip(r,f['sigma'])] for r in f['u']],f['vt']),a)
    def test_rank(self):self.assertEqual(self.na.rank([1+2**-52,1],rtol=1-2**-52)['rank'],2)
    def test_pinv(self):self.close(self.na.pinv(self.na.svd([[1,2],[2,4],[3,6]])),[[1/70,2/70,3/70],[2/70,4/70,6/70]])
    def test_lstsq(self):self.close(self.na.lstsq(self.na.svd([[1,1,0],[0,0,2]]),[2,4]),[[1],[1],[2]])
    def test_project(self):self.close(self.na.project(self.na.svd([[1,1,0],[0,0,2]]),[1,-1,0],'right_null'),[[1],[-1],[0]])
    def test_basis(self):
        q=self.na.basis(self.na.svd([[1,1,0],[0,0,2]]),'right_null');self.close(matmul(q,transpose(q)),[[.5,-.5,0],[-.5,.5,0],[0,0,0]])
    def test_tikhonov(self):
        tiny=float.fromhex('0x1p-1074');self.assertEqual(self.na.tikhonov({'u':[[1]],'sigma':[tiny],'vt':[[1]]},[tiny],tiny),[[.5]])
    def test_ffi_native_errors(self):
        for code,fn in [(6,lambda:self.na.dot([math.nan],[1])),(7,lambda:self.na.scale_vec(2,[float.fromhex('0x1.fffffffffffffp+1023')])),(9,lambda:self.na.lu([[1,2],[2,4]])),(10,lambda:self.na.eigh([[1,2],[0,1]])),(11,lambda:self.na.cholesky([[1,0],[0,-1]])),(14,lambda:self.na.svd([[1,2],[3,4]],max_sweeps=0)),(16,lambda:self.na.layout('svd',10000,10000))]:
            with self.subTest(code=code):
                with self.assertRaises(NumAlgError) as e:fn()
                self.assertEqual(e.exception.code,code)
    def test_bad_dimensions(self):
        for fn in [lambda:self.na.gemm([[1,2]],[[1,2]]),lambda:self.na.add_mat([[1,2]],[[1],[2]]),lambda:self.na.dot([],[]),lambda:self.na.raw('dot',2,a=[1],b=[1,2]),lambda:self.na.svd([[1,2],[3]]),lambda:self.na.layout('dot',2**32),lambda:self.na.layout('dot',2.5)]:
            with self.subTest(fn=fn):
                with self.assertRaises((ValueError,TypeError)):fn()
    def test_explicit_path(self):
        with tempfile.TemporaryDirectory() as d:
            with self.assertRaises(FileNotFoundError):NumAlg(pathlib.Path(d)/'missing.so')
    def test_no_partial_input_mutation(self):
        a=[1.,float.fromhex('0x1.fffffffffffffp+1023')];old=list(a)
        with self.assertRaises(NumAlgError):self.na.scale_vec(2,a)
        self.assertEqual(a,old)
    def test_zero_rank(self):self.assertEqual(self.na.basis(self.na.svd([[0,0,0],[0,0,0]]),'right_null'),[[1,0,0],[0,1,0],[0,0,1]])
    def test_extreme_scales(self):
        s=self.na.svd([[1e200,0],[0,1e-200]])['sigma'];self.close(s[0]/1e200,1);self.close(s[1]/1e-200,1)
if __name__=='__main__':unittest.main()
