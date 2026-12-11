"""Run against an installed NumAlg wheel and shared library. No SciPy in engine."""
from pathlib import Path
import csv,sys
import scipy, scipy.linalg as la
from scipy.optimize import linear_sum_assignment
import numpy as np
from vmar_numalg import NumAlg, NumAlgError
na=NumAlg()
rng=np.random.default_rng(20261210)
print(sys.version.split()[0],np.__version__,scipy.__version__,file=sys.stderr)
writer=csv.writer(sys.stdout)
writer.writerow(['case','error','limit','margin','residual'])
def error(x,y):
    return la.norm(np.asarray(x)-y)/max(1,la.norm(y))
def check(name,e,t,z):
    q=z['quality']
    writer.writerow([name,e,t,q['margin'],q['residual']])
    assert e<=t and q['residual']<=1e-9,(name,e,t)
def negative(name,func,codes):
    try:func()
    except NumAlgError as e:
        assert e.code in codes,(name,e)
        writer.writerow([name,'ERR_'+str(e.code),'expected','',''])
    else:raise AssertionError(name)
def schur(name,a):
    z=na.schur(a)
    q,t=np.array(z['Q']),np.array(z['T'])
    sub=np.diag(t,-1)!=0
    assert not np.any(np.tril(t,-2)) and not np.any(sub[:-1]&sub[1:])
    dist=abs((np.array(z['wr'])+1j*np.array(z['wi']))[:,None]-la.eigvals(a))
    err=dist[linear_sum_assignment(dist)].max()/max(1,la.norm(a))
    check(name,max(err,error(q@t@q.T,a),la.norm(q.T@q-np.eye(len(a)))),2e-10,z)
def ric(name,a,b,q,r,disc):
    z=(na.dare if disc else na.care)(a,b,q,r)
    x,k=np.asarray(z['X']),np.asarray(z['K'])
    y=(la.solve_discrete_are if disc else la.solve_continuous_are)(a,b,q,r)
    gain=la.solve(r+b.T@y@b,b.T@y@a) if disc else la.solve(r,b.T@y)
    poles=la.eigvals(a-b@k)
    margin=1-max(abs(poles)) if disc else -max(poles.real)
    assert margin>0 and np.allclose(x,x.T) and min(la.eigvalsh(x))>=-1e-10
    check(name,max(error(x,y),error(k,gain),abs(margin-z['quality']['margin'])/max(1,margin)),2e-8,z)
data={}
with (Path(__file__).parent/'matrices.csv').open() as f:
    for i,k,n,m,v in list(csv.reader(f))[1:]:
        data.setdefault(i,{})[k]=np.fromstring(v,sep=' ').reshape(int(n),int(m))
for i,obj in data.items():
    a=obj['A']
    if 'Q' in obj:schur(i,a)
    elif i in ('singC','multiD'):
        negative(i,lambda:na.sylvester(a,obj['B'],obj['C'],discrete=i=='multiD'),[13])
    elif i=='cercaC':
        z=na.sylvester(a,obj['B'],obj['C'])
        assert z['quality']['pivot_ratio']<1e-10
        check(i,error(z['X'],np.ones((1,1))),2e-9,z)
    elif 'B' in obj:
        z=na.lyapunov(a,(obj['C']+obj['C'].T)/2,discrete='D' in i) if i.startswith('lyap') else na.sylvester(a,obj['B'],obj['C'],discrete='D' in i)
        check(i,error(z['X'],obj['X']),2e-9,z)
    else:
        z=na.expm(a)
        check(i,error(z['X'],obj['X']),2e-10,z)
for n in [1,2,3,6,12]:
    for j in range(4):
        idx=f'{n}_{j}'
        a=rng.normal(size=(n,n))/np.sqrt(n)
        schur('schur'+idx,a)
        z=na.expm(a)
        check('exp'+idx,error(z['X'],la.expm(a)),2e-10,z)
        m=n+1
        b=rng.normal(size=(m,m))/np.sqrt(m)
        x=rng.normal(size=(n,m))
        for disc in [False,True]:
            tag=('D' if disc else 'C')+idx
            f=.2*a if disc else .2*a-np.eye(n)
            g=.2*b if disc else .2*b-np.eye(m)
            c=x-f@x@g if disc else f@x+x@g
            z=na.sylvester(f,g,c,discrete=disc)
            check('syl'+tag,error(z['X'],x),2e-9,z)
            y=x@x.T
            c=y-f@y@f.T if disc else -(f@y+y@f.T)
            z=na.lyapunov(f,(c+c.T)/2,discrete=disc)
            check('lyap'+tag,error(z['X'],y),2e-9,z)
            p=1 if j%2 else min(n+1,3)
            u=rng.normal(size=(n,p))
            r0=rng.normal(size=(p,p))
            ric('ric'+tag,f if j<2 else .4*a+(.85 if disc else -.1)*np.eye(n),u,
                np.eye(n)+y,r0@r0.T+np.eye(p),disc)
for disc in [False,True]:
    fun=na.dare if disc else na.care
    tag='D' if disc else 'C'
    for name,args,err in [('uncontrollable',(1.5,0,1,1),13),('undetectable',(1.5,1,0,1),13),
                         ('Rzero',(1,1,1,0),11),('Qneg',(1,1,-1,1),11)]:
        negative(name+tag,lambda:fun(*[[[a]] for a in args]),[err])
    ric('stable_unobserved'+tag,np.array([[-.5]]),np.array([[0.]]),np.zeros((1,1)),np.eye(1),disc)
    ric('double_integrator'+tag,np.array([[1.,1.],[0.,1.]]) if disc else np.array([[0.,1.],[0.,0.]]),
        np.array([[0.],[1.]]),np.diag([1.,0.]),np.eye(1),disc)
negative('overflow',lambda:na.expm([[1000.]]),[7])
negative('nonfinite',lambda:na.schur([[np.nan]]),[6])
