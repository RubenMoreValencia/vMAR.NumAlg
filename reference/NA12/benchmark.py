"""Paired host+FFI time; old explicit blocks vs new native, same library. Resource counts are not RSS."""
import csv,sys,time,statistics,random
from vmar_numalg import NumAlg
na=NumAlg();d=na.structured('dual');ad=na.differential();rng=random.Random(1207);rows=[]
def median(fn):
    for _ in range(3):fn()
    ts=[]
    for _ in range(9):
        start=time.perf_counter_ns();fn();ts.append((time.perf_counter_ns()-start)/1e6)
    return statistics.median(ts)
def wB(m,n,p):return 8*(m*n+n*p+m*p)+16*(m+n+p)+64,4*(m+n+p)+16
def old_bytes(op,n,p):
    if op=='gemm':
        # sizes=(4n²,2np,0...,2np), output staged and workspace 2np
        return 8*(4*n*n+2*n*p+3*2*n*p)
    m=2*n; wd,wi=wB(m,m,1); lu=8*(m*m+2*(m*m+m)+wd)+8*(wi+m)
    wd,wi=wB(m,m,p); solve=8*(m*m+m+m*p+2*m*p+wd)+8*(wi+m)
    return max(lu,solve)
for n in (8,32,64,128):
    p=4;A=[[rng.uniform(-.2,.2)+(n if i==j else 0) for j in range(n)] for i in range(n)];T=[[rng.uniform(-.2,.2) for _ in range(n)] for _ in range(n)];B=[[rng.random() for _ in range(p)] for _ in range(n)];U=[[rng.random() for _ in range(p)] for _ in range(n)];a=d.pair(A,T);b=d.pair(B,U)
    for op in ('gemm','solve'):
        old=getattr(d,op+'_blocks');new=getattr(d,op);x=old(a,b);y=new(a,b);err=max(abs(v-w) for P,Q in ((x.real,y.real),(x.imag,y.imag)) for R,S in zip(P,Q) for v,w in zip(R,S));assert err<=1e-10
        oldms=median(lambda:old(a,b));newms=median(lambda:new(a,b));z=ad.layout('gemm' if op=='gemm' else 'solve_dual',n,n,p);rows.append((op,n,p,oldms,newms,oldms/newms,old_bytes(op,n,p),z['ffi_bytes'],err))
# Actual layout queries: no allocation. Report per-call limit as status, not a measured runtime.
with open(sys.argv[1],'w',newline='') as f:
    w=csv.writer(f);w.writerow(['op','n','p','old_ms','new_ms','speedup','old_ffi_bytes_peak','new_ffi_bytes','max_abs_difference']);w.writerows(rows)
for r in rows:print(*r)
# Actual layout queries, no numerical allocations; dimensions are not tested runtimes.
from vmar_numalg import NumAlgError

def fits_old(op,n):
    try:
        if op=='gemm': na.layout('gemm',2*n,2*n,4)
        else:na.layout('lu',2*n,2*n);na.layout('lu_solve',2*n,2*n,4)
        return True
    except NumAlgError as e:
        if e.code!=16:raise
        return False

def fits_new(op,n):
    try:ad.layout('gemm' if op=='gemm' else 'solve_dual',n,n,4);return True
    except NumAlgError as e:
        if e.code!=16:raise
        return False

def max_n(f,op):
    lo,hi=1,10000
    while lo+1<hi:
        mid=(lo+hi)//2
        if f(op,mid):lo=mid
        else:hi=mid
    assert f(op,lo) and not f(op,lo+1);return lo
with open(sys.argv[1].replace('.csv','_layout.csv'),'w',newline='') as f:
    w=csv.writer(f);w.writerow(['op','rhs','old_max_n_query','new_max_n_query'])
    for op in ('gemm','solve'):
        a,b=max_n(fits_old,op),max_n(fits_new,op);w.writerow([op,4,a,b]);print('layout only',op,a,b)
v=[rng.random() for _ in range(256)];T=[[rng.random() for _ in v] for _ in range(32)]
with open(sys.argv[1].replace('.csv','_tangents.csv'),'w',newline='') as f:
    w=csv.writer(f);w.writerow(['directions','block','calls','median_ms','max_ffi_bytes'])
    for k in (1,4,8,16,32):
        def fn():return [ad.unary('tanh',v,T[i:i+k]) for i in range(0,32,k)]
        ms=median(fn);bytes_=ad.layout('unary',256,context=8,k=k)['ffi_bytes'];w.writerow([32,k,32//k,ms,bytes_]);print('tangent block',k,ms,bytes_)
