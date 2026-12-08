#!/usr/bin/env python3
"""Reference only: exact rational binary64 operations, no native engine."""
import json, math, struct, csv, sys
from fractions import Fraction as F
from pathlib import Path
P=Path(__file__).resolve().parent
MAX_BITS=0x7fefffffffffffff
MAX=F.from_float(sys.float_info.max)
THRESHOLD=MAX+F(2)**970
class Range(Exception): pass
class Nonfinite(Exception): pass

def f(x):
    v=float.fromhex(x)
    if not math.isfinite(v): raise Nonfinite()
    return F.from_float(v)
def fl(q):
    if abs(q)>=THRESHOLD: raise Range()
    try: return float(q).hex()
    except OverflowError: raise Range()
def bitsval(i): return F.from_float(struct.unpack('>d',i.to_bytes(8,'big'))[0])
def sqrt_round(q):
    if q>=THRESHOLD**2: raise Range()
    lo,hi=0,MAX_BITS
    while lo<hi:
        mid=(lo+hi+1)//2
        if bitsval(mid)**2<=q: lo=mid
        else: hi=mid-1
    if lo==MAX_BITS: return sys.float_info.max.hex()
    midpoint=(bitsval(lo)+bitsval(lo+1))/2
    if q>midpoint**2 or (q==midpoint**2 and lo%2): lo+=1
    return struct.unpack('>d',lo.to_bytes(8,'big'))[0].hex()
def dot(a,b): return sum((x*y for x,y in zip(a,b,strict=True)),F(0))
def solve(c):
    op=c['op']; a=c['args'];
    try:
        if op=='copy':
            for x in a[0]: f(x)
            return 'OK',[float.fromhex(x).hex() for x in a[0]]
        if op=='transpose':
            for row in a[0]:
                for x in row: f(x)
            return 'OK',[[float.fromhex(x).hex() for x in row] for row in zip(*a[0])]
        if op in ('gemv','gemm','frobenius','scale_mat','add_mat','sub_mat','copy_mat'):
            A=[[f(x) for x in row] for row in a[0]]
            if op=='gemv': v=[fl(dot(row,[f(x) for x in a[1]])) for row in A]
            elif op=='gemm':
                B=[[f(x) for x in row] for row in a[1]];v=[[fl(dot(row,col)) for col in zip(*B)] for row in A]
            elif op=='frobenius': v=sqrt_round(sum((x*x for row in A for x in row),F(0)))
            elif op=='scale_mat': v=[[fl(f(a[1])*x) for x in row] for row in A]
            elif op=='copy_mat': v=[[float.fromhex(x).hex() for x in row] for row in a[0]]
            else:
                B=[[f(x) for x in row] for row in a[1]];v=[[fl(x+y if op=='add_mat' else x-y) for x,y in zip(r,s,strict=True)] for r,s in zip(A,B,strict=True)]
            return 'OK',v
        x=[f(v) for v in a[0]]
        y=[f(v) for v in a[1]] if op in ('dot','distance','outer','add','sub','axpy') else None
        if op=='dot': v=fl(dot(x,y))
        elif op=='l1': v=fl(sum(map(abs,x),F(0)))
        elif op=='l2': v=sqrt_round(dot(x,x))
        elif op=='linf': v=fl(max(map(abs,x)))
        elif op=='distance': v=sqrt_round(sum(((i-j)**2 for i,j in zip(x,y,strict=True)),F(0)))
        elif op=='outer': v=[[fl(i*j) for j in y] for i in x]
        elif op=='scale': v=[fl(f(a[1])*i) for i in x]
        elif op=='add': v=[fl(i+j) for i,j in zip(x,y,strict=True)]
        elif op=='sub': v=[fl(i-j) for i,j in zip(x,y,strict=True)]
        elif op=='axpy': v=[fl(f(a[2])*i+j) for i,j in zip(x,y,strict=True)]
        else: raise ValueError(op)
        return 'OK',v
    except Range: return 'ERR_RANGE',None
    except Nonfinite: return 'ERR_NONFINITE',None

def main():
    cases=json.loads((P/'banco_numerico.json').read_text())
    rows=[]
    for c in cases:
        status,value=solve(c); passed=(status==c['status'] and value==c['expected'])
        rows.append(dict(id=c['id'],op=c['op'],status=status,resultado=json.dumps(value),criterio='bit exacto / status',pass_oracle=passed))
    with (P/'resultados_oraculo.csv').open('w',newline='') as out:
        w=csv.DictWriter(out,fieldnames=rows[0]);w.writeheader();w.writerows(rows)
    print(f"Oráculo Python: {sum(r['pass_oracle'] for r in rows)}/{len(rows)} PASS; no se ejecutó NumAlg C23")
    for r in rows:
        if not r['pass_oracle']: print(r)
    assert all(r['pass_oracle'] for r in rows)
if __name__=='__main__': main()
