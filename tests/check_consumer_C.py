import csv, math, sys
expected={'C01':[7-3*math.sqrt(2),7+3*math.sqrt(2)],'C02':[0,0],'C03':[math.sqrt(70),0],'C04':[0]*5,'C05':[1],'C06':[1/70,2/70,3/70,2/70,4/70,6/70],'C07':[4/70,8/70],'C08':[4/14,8/14,12/14],'C09':[.8,-.4,-.4,.2],'C10':[1,1,2],'C11':[s*b/(s*s+1e-6) for s,b in zip([1,.01,.0001],[1,.01,.0011])],'C12':[.5],'C13':[1,1]}
with open(sys.argv[1]) as f: rows=list(csv.DictReader(f))
assert len(rows)==sum(map(len,expected.values()))
assert {(r['id'],int(r['index'])) for r in rows}=={(k,i) for k,v in expected.items() for i in range(len(v))}
for r in rows:
    ref=expected[r['id']][int(r['index'])];val=float(r['value']);assert math.isfinite(val) and abs(val-ref)<=1e-12*max(abs(ref),1),r
print(f'Consumidor C instalado: {len(expected)}/{len(expected)} casos, {len(rows)} valores PASS')
