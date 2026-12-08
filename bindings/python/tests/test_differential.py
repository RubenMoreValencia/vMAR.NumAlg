import math,unittest
from fractions import Fraction
from vmar_numalg import NumAlg,NumAlgError
class DifferentialTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):cls.na=NumAlg();cls.ad=cls.na.differential()
    def test_unary(self):
        x=.37
        for op,f,d in [('exp',math.exp(x),math.exp(x)),('log',math.log(x),1/x),('sqrt',math.sqrt(x),.5/math.sqrt(x)),('pow_int',x**-3,-3*x**-4),('sin',math.sin(x),math.cos(x)),('cos',math.cos(x),-math.sin(x)),('tan',math.tan(x),1/math.cos(x)**2),('tanh',math.tanh(x),1-math.tanh(x)**2),('sigmoid',1/(1+math.exp(-x)),math.exp(-x)/(1+math.exp(-x))**2),('neg',-x,-1)]:
            v,t=self.ad.unary(op,[x],[[1],[3],[-2]],exponent=-3 if op=='pow_int' else 1)
            self.assertAlmostEqual(v[0],f,places=13)
            for u,w in zip(t,[d,3*d,-2*d]):self.assertAlmostEqual(u[0],w,places=11)
    def test_binary(self):
        for op,f,d in [('add',5,7),('sub',-1,-1),('mul',6,17),('div',2/3,1/9),('atan2',math.atan2(2,3),1/13)]:
            v,t=self.ad.binary(op,[2],[[3]],[3],[[4]])
            self.assertAlmostEqual(v[0],f);self.assertAlmostEqual(t[0][0],d)
    def test_division(self):
        for dom,s in [('complex',-1),('dual',0),('split',1)]:
            c=self.na.structured(dom);a=c.pair([[2]],[[3]]);b=c.pair([[4]],[[1]])
            x=c.divide(a,b);self.assertEqual(x.real[0][0],float(Fraction(8-3*s,16-s)));self.assertEqual(x.imag[0][0],float(Fraction(10,16-s)))
        c=self.na.structured('complex');q=2**-1074
        self.assertEqual(c.divide(c.pair([[q]],[[q]]),c.pair([[q]],[[q]])).as_complex(),[[1+0j]])
        for dom,z in [('dual',(0,1)),('split',(1,1))]:
            c=self.na.structured(dom);b=c.pair([[z[0]]],[[z[1]]]);self.assertRaises(NumAlgError,c.divide,b,b)
    def test_exact_reduction(self):
        c=self.na.structured('complex');a=c.pair([[1e16,1,-1e16]],[[1e16,0,-1e16]]);b=c.pair([[1],[1],[1]],[[1],[1],[1]])
        self.assertEqual(c.gemm(a,b),c.gemm_blocks(a,b));self.assertEqual(c.gemm(a,b).as_complex(),[[1+1j]])
    def test_multiplane(self):
        A=[[2,1],[1,3]];B=[[1],[2]];At=[[[1,0],[0,1]],[[0,1],[0,0]]];Bt=[[[0],[0]],[[1],[0]]]
        for op in ('gemm','solve'):
            z=getattr(self.ad,op)(A,At,B,Bt)
            for i in range(2):self.assertEqual(z[i+1],getattr(self.ad,op)(A,[At[i]],B,[Bt[i]])[1])
        z=self.ad.solve(A,At,B,Bt);self.assertAlmostEqual(z[0][0][0],.2);self.assertAlmostEqual(z[0][1][0],.6)
        for i in range(2):
            left=self.na.add_mat(self.na.gemm(A,z[i+1]),self.na.gemm(At[i],z[0]));self.assertLess(self.na.norm_frobenius(self.na.sub_mat(left,Bt[i])),1e-14)
    def test_qr(self):
        for A in ([[1,10],[2,3],[3,4]],[[1,5,2],[2,0,3]],[[0,1],[0,1]],[[0,0],[0,0]]):
            f=self.ad.qr(A,diagnostics=True);self.assertLess(f['quality']['reconstruction'],1e-14);self.assertLess(f['quality']['orthogonality'],1e-14);self.assertTrue(all(v>=0 for v in f['diagonal']))
    def test_errors(self):
        for op,x in [('log',0),('sqrt',0)]:self.assertRaises(NumAlgError,self.ad.unary,op,[x],[[1]])
        self.assertRaises(NumAlgError,self.ad.binary,'atan2',[0],[[1]],[-1],[[1]])
        with self.assertRaises(NumAlgError) as c:self.ad.layout('gemm',100000,100000,100000)
        self.assertEqual(c.exception.code,16)
    def test_saturation(self):
        _,t=self.ad.unary('tanh',[40],[[1]])
        self.assertGreater(t[0][0],0)
        _,t=self.ad.unary('exp',[-800],[[1e300]])
        self.assertGreater(t[0][0],0)
