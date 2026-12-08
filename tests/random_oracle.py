"""Seeded bit-pattern contrast; generates native fixtures, no NumAlg in oracle."""
import importlib.util, pathlib, random, struct, json
p=pathlib.Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location('oracle',p/'reference/A/oraculo.py'); o=importlib.util.module_from_spec(spec);spec.loader.exec_module(o)
r=random.Random(20261207)
def value():
    e=r.choice([0,1,2,1022,1023,2045,2046,r.randrange(2047)])
    b=(r.randrange(2)<<63)|(e<<52)|r.getrandbits(52)
    return struct.unpack('>d',b.to_bytes(8,'big'))[0].hex()
rows=[]
for i in range(300):
    n=r.randrange(1,9); a=[value() for _ in range(n)];b=[value() for _ in range(n)]
    if i%5==0: b=a[:]
    if i%7==0: a=[a[0],a[0], '0x1p+0'];b=['0x1p+0','-0x1p+0','0x1p+0']
    for op,args in [('dot',[a,b]),('distance',[a,b]),('l2',[a]),('l1',[a])]:
        c={'id':f'R{i:03d}_{op}','op':op,'args':args};c['status'],c['expected']=o.solve(c);rows.append(c)
(p/'tests/random_bank.json').write_text(json.dumps(rows,indent=1)+'\n')
