import math, unittest
from fractions import Fraction
from vmar_numalg import NumAlg,NumAlgError

class StructuredTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls): cls.na=NumAlg()
    def test_exact_cancellation(self):
        c=self.na.structured(); A=c.cartesian([[1e16+1j,1,-1e16-1j]]); B=c.cartesian([[1],[1],[1]])
        self.assertEqual(c.gemm(A,B).as_complex(),[[1+0j]])
        # Separate rounded products would lose the unit in the real part.
        a=c.cartesian([[1e16+1e16j,1]]); b=c.cartesian([[1+1j,1]])
        self.assertEqual(c.dot(a,b),2e16+0j)
        a=c.cartesian([[1e16+1e16j,1]]); b=c.cartesian([[1-1j,1]])
        self.assertEqual(c.dot(a,b),1-2e16j)
    def test_contexts(self):
        for name,s in [('complex',-1),('dual',0),('split',1)]:
            with self.subTest(name=name):
                c=self.na.structured(name); a=c.pair([[2]],[[3]]); b=c.pair([[1]],[[-2]])
                self.assertEqual(c.gemm(a,b),c.pair([[2-6*s]],[[-1]]))
                self.assertEqual(c.add(a,b),c.pair([[3]],[[1]]))
                self.assertEqual(c.sub(a,b),c.pair([[1]],[[5]]))
                self.assertEqual(c.solve(a,c.gemm(a,b)),b)
                self.assertEqual(c.conjugate(a),c.pair([[2]],[[-3]]))
    def test_zero_divisors(self):
        for name,a,b in [('dual',0,1),('split',1,1)]:
            c=self.na.structured(name)
            with self.assertRaises(NumAlgError): c.solve(c.pair([[a]],[[b]]),c.pair([[1]],[[0]]))
            with self.assertRaises(ValueError): c.norm(c.pair([[a]],[[b]]))
    def test_polar(self):
        c=self.na.structured();a=c.from_polar(5,math.atan2(4,3)); z=a.as_complex()[0][0]
        self.assertAlmostEqual(z.real,3);self.assertAlmostEqual(z.imag,4)
        r,t=c.to_polar(a);self.assertAlmostEqual(r,5);self.assertAlmostEqual(t,math.atan2(4,3))
        self.assertEqual(c.to_polar(c.from_polar(0,2)),(0,0))
        self.assertEqual(c.to_polar(c.cartesian([[-1-0j]])),(1,math.pi))
        with self.assertRaises(ValueError):c.from_polar(-1,0)
        with self.assertRaises(ValueError):c.from_polar(1,math.inf)
    def test_complex(self):
        c=self.na.structured(); a=c.cartesian([[1+1j,0],[0,2-1j]]);b=c.cartesian([[3+1j],[1+3j]])
        x=c.solve(a,b).as_complex();self.assertAlmostEqual(abs(x[0][0]-(2-1j)),0);self.assertAlmostEqual(abs(x[1][0]-(-.2+1.4j)),0)
        self.assertEqual(c.adjoint(a).as_complex(),[[1-1j,0],[0,2+1j]])
        self.assertEqual(c.rank(a)['rank'],2)
    def test_spectral(self):
        c=self.na.structured(); a=c.cartesian([[2,1j],[-1j,2]])
        w=c.eigh_values(a)['values'];self.assertAlmostEqual(w[0],1);self.assertAlmostEqual(w[1],3)
        b=c.cartesian([[1,1j,0],[0,0,2]]); x=c.lstsq(b,c.cartesian([[2],[4]])).as_complex()
        for v,t in zip(x,[1,-1j,2]):self.assertAlmostEqual(abs(v[0]-t),0)
        self.assertEqual(c.rank(b)['rank'],2)
        p=c.pinv(b);self.assertEqual(p.shape,(3,2));self.assertAlmostEqual(abs(p.as_complex()[1][0]+.5j),0)
        q=2**-1074; x=c.tikhonov(c.cartesian([[q]]),c.cartesian([[q]]),q);self.assertEqual(x.as_complex(),[[.5+0j]])
    def test_rank_split(self):
        c=self.na.structured(); f={'sigma':[1,math.nextafter(1,0)],'quality':{}}
        with self.assertRaises(ValueError):c._rank(f,math.nextafter(1,0),0,1e-10)
    def test_invalid(self):
        c=self.na.structured();d=self.na.structured('dual');a=c.cartesian([[1]])
        with self.assertRaises(ValueError):c.gemm(a,d.pair([[1]],[[0]]))
        with self.assertRaises(ValueError):c.pair([[1]],[[math.inf]])
        with self.assertRaises(ValueError):c.pair([[1]],[[0,1]])
        with self.assertRaises(ValueError):c.eigh_values(c.cartesian([[1j]]))
        with self.assertRaises(ValueError):d.pinv(d.pair([[1]],[[0]]))
        with self.assertRaises(ValueError):self.na.structured('quaternion')

if __name__=='__main__':unittest.main()
