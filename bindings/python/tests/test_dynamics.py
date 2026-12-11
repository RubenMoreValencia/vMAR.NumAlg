import unittest
import math
from vmar_numalg import NumAlg, NumAlgError

class DynamicsTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.na=NumAlg()

    def test_schur(self):
        z=self.na.schur([[0,-1],[1,0]])
        self.assertEqual(z['wi'],[1.,-1.])

    def test_exp(self):
        self.assertAlmostEqual(self.na.expm([[0,3],[0,0]])['X'][0][1],3.)

    def test_equations(self):
        a=[[-.5]]
        for discrete in (True,False):
            x=self.na.sylvester(a,a,[[1]],discrete=discrete)['X'][0][0]
            self.assertAlmostEqual(x,4/3 if discrete else -1)
            x=self.na.lyapunov(a,[[1]],discrete=discrete)['X'][0][0]
            self.assertAlmostEqual(x,4/3 if discrete else 1)

    def test_lqr(self):
        for f,v in [(self.na.care,1+math.sqrt(2)),(self.na.dare,(1+math.sqrt(5))/2)]:
            z=f(*([[[1]]]*4))
            self.assertAlmostEqual(z['X'][0][0],v)
            self.assertGreater(z['quality']['margin'],0)
            pole=1-z["K"][0][0]
            self.assertTrue(abs(pole)<1 if f==self.na.dare else pole<0)

    def test_invalid(self):
        with self.assertRaises(ValueError): self.na.expm([[1,2]])
        with self.assertRaises(NumAlgError): self.na.care([[1]],[[0]],[[1]],[[1]])
        with self.assertRaises(NumAlgError): self.na.dare([[1]],[[1]],[[0]],[[1]])
        with self.assertRaises(NumAlgError): self.na.lyapunov([[0]],[[1]])
        with self.assertRaises(NumAlgError): self.na.expm([[float('inf')]])
