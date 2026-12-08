import json, pathlib, sys
p=pathlib.Path(__file__).resolve().parents[1]
random_mode='--random' in sys.argv
cases=json.loads((p/('tests/random_bank.json' if random_mode else 'reference/A/banco_numerico.json')).read_text())
def lit(x): return {'nan':'NAN','inf':'INFINITY','-inf':'-INFINITY'}.get(x,x)
def flat(a): return [x for r in a for x in r] if isinstance(a[0],list) else a
def decl(name,a): return f'double {name}[]={{'+','.join(map(lit,flat(a)))+'};'
def vec(name,a):return f'V({name},{len(a)})'
def mat(name,a):return f'M({name},{len(a)},{len(a[0])})'
lines=['#include "test_common.h"','int main(void){']
for c in cases:
 op=c['op']; a=c['args']; x=a[0]; matrix=isinstance(x[0],list); lines+=['{',decl('a',x)]
 scalar=op in ('dot','l1','l2','linf','distance','frobenius'); expected=c['expected']; status='VMAR_NA_'+c['status'];
 if op in ('dot','distance','outer','add','sub','axpy','gemv','gemm','add_mat','sub_mat'):lines.append(decl('b',a[1]))
 av=mat('a',x) if matrix else vec('a',x)
 if scalar:
  args=av+(','+vec('b',a[1]) if op in ('dot','distance') else '')+',&o'; name={'l1':'norm_l1','l2':'norm_l2','linf':'norm_linf','distance':'distance_l2','frobenius':'norm_frobenius'}.get(op,op);lines.append('double o=77;'); check=f'bits_equal(o,{lit(expected)})' if expected is not None else 'o==77'
 else:
  if expected is not None: shape=(len(expected),len(expected[0])) if isinstance(expected[0],list) else (len(expected),1)
  elif op=='gemm':shape=(len(x),len(a[1][0]))
  elif op=='gemv':shape=(len(x),1)
  elif op=='outer':shape=(len(x),len(a[1]))
  elif matrix:shape=(len(x[0]),len(x)) if op=='transpose' else (len(x),len(x[0]))
  else:shape=(len(x),1)
  m,n=shape; count=m*n; lines.append(f'double o[{count}],w[{count}]; for(size_t i=0;i<{count};i++)o[i]=77;'); ov=f'MO(o,{m},{n})' if op in ('outer','gemm','transpose','scale_mat','add_mat','sub_mat','copy_mat') else f'VO(o,{m})'; args=av; name={'copy':'copy_vec','scale':'scale_vec','add':'add_vec','sub':'sub_vec'}.get(op,op)
  if op in ('scale','scale_mat'):args=lit(a[1])+','+args
  if op=='axpy':args=lit(a[2])+','+args
  if op in ('outer','add','sub','axpy','gemv','gemm','add_mat','sub_mat'):args+=','+(mat('b',a[1]) if isinstance(a[1][0],list) else vec('b',a[1]))
  args+=','+ov+f',W(w,{count})'
  if expected is not None:lines.append(decl('e',expected));check=f'equal_array(o,e,{count})'
  else:check=f'all77(o,{count})'
 lines.append(f'TEST("{c["id"]}",vmar_na_{name}({args})=={status} && ({check}));');lines.append('}')
lines+=['return finish();','}'];(p/('tests/random_cases.c' if random_mode else 'tests/fixtures.c')).write_text('\n'.join(lines)+'\n')
