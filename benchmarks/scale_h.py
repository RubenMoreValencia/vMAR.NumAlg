import csv,sys,ctypes as ct,time,statistics
import numpy as np
from vmar_numalg import NumAlg
na=NumAlg()
rng=np.random.default_rng(20261210)
w=csv.writer(sys.stdout)
w.writerow(['n','op','m','workspace_bytes','median_ms_including_python','residual','margin'])
layout=na._lib.vmar_nah_layout
layout.argtypes=[ct.c_int,ct.c_size_t,ct.c_size_t,ct.POINTER(ct.c_size_t)]
for n in (2,12,32,64,128,256,512):
    a=rng.normal(size=(n,n))*(.2/np.sqrt(n))
    f=a-np.eye(n)
    b=rng.normal(size=(n,2))
    q=np.eye(n)
    ops=[lambda:na.schur(a),lambda:na.expm(a),lambda:na.sylvester(f,f,q),
         lambda:na.sylvester(a,a,q,discrete=True),lambda:na.lyapunov(f,q),
         lambda:na.lyapunov(a,q,discrete=True),lambda:na.care(f,b,q,np.eye(2)),
         lambda:na.dare(a,b,q,np.eye(2))]
    for op,run in enumerate(ops,1):
        if n>(512 if op==1 else 128 if op<=6 else 64):continue
        m=n if op<=6 else 2
        sizes=(ct.c_size_t*4)()
        assert layout(op,n,m,sizes)==0
        run()
        times=[]
        for _ in range(5):
            t=time.perf_counter_ns();z=run();times.append((time.perf_counter_ns()-t)*1e-6)
        w.writerow([n,op,m,8*sizes[2]+ct.sizeof(ct.c_size_t)*sizes[3],statistics.median(times),z['quality']['residual'],z['quality']['margin']])
        sys.stdout.flush()
