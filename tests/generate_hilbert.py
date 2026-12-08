import json, sys
from pathlib import Path
base=Path(__file__).resolve().parents[1]
x=json.loads((base/'reference/B_paired/hilbert_input.json').read_text())
lines=['/* Generated from sealed binary64 inputs. Do not regenerate the inputs during validation. */','#ifndef NUMALG_HILBERT_INPUT_H','#define NUMALG_HILBERT_INPUT_H']
for case in x['cases']:
    n=case['n'];lines.extend([f'static const double h{n}[]={{'+','.join(case['a'])+'};',f'static const double b{n}[]={{'+','.join(case['b'])+'};'])
lines.append('#endif')
Path(sys.argv[1] if len(sys.argv)>1 else base/'benchmarks/hilbert_inputs.h').write_text('\n'.join(lines)+'\n')
