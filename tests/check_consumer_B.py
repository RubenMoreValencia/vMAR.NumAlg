import csv, math, sys
expected={'B01':[2,1,2],'B02':[2,1,2],'B03':[1,2],'B04':[1,0,0,1],'B05':[1,0,1,1,1,2],'B06':[1,0,0,1],'B07':[7/6,.5],'B08':[0,0],'B09':[4,2,2,3],'B10':[-1,math.log(2)],'B11':[1/12,-8/12,0,8/12,-1/12],'B12':[1,2],'B13':[1e-6],'B14':[.25,1/3],'B15':[1,2]}
with open(sys.argv[1]) as f: rows=list(csv.DictReader(f))
assert len(rows)==sum(map(len,expected.values()))
assert {(r['id'],int(r['index'])) for r in rows}=={(k,i) for k,v in expected.items() for i in range(len(v))}
for r in rows:
    ref=expected[r['id']][int(r['index'])];val=float(r['value']);assert math.isfinite(val) and abs(val-ref)<=1e-12*max(abs(ref),1),r
    if r['id']=='B13':assert abs(val/ref-1)<=1e-12,r
print(f'Consumidor B instalado: {len(expected)}/{len(expected)} casos, {len(rows)} valores PASS')
