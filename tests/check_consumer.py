"""Analytic exact ordinary fixtures for installed consumer, not R oracle."""
import csv,sys
expected={'R01':[5],'R02':[7],'R03':[4],'R04':[12],'R05':[5],'R06':[3,4,5,6,8,10],'R07':[-2,-2],'R08':[-2,4,-2,13],'R09':[1,4,2,5,3,6],'R10':[5]}
with open(sys.argv[1]) as f: rows=list(csv.DictReader(f))
assert len(rows)==sum(map(len,expected.values()))
assert {(r['id'],int(r['index'])) for r in rows}=={(k,i) for k,v in expected.items() for i in range(len(v))}
for r in rows: assert float(r['value'])==expected[r['id']][int(r['index'])],r
print('Consumidor instalado C23: 10/10 casos, 24 valores PASS')
