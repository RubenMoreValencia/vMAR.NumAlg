"""Freeze paired inputs from the historical SciPy construction, not from NumAlg.
Run only to create a new reference revision; validation consumes the sealed JSON."""
import numpy as np, scipy.linalg as la, scipy, json
from pathlib import Path
out={'numpy':np.__version__,'scipy':scipy.__version__,'construction':'scipy.linalg.hilbert(n); b=A@ones(n); inputs stored as binary64 hexadecimal','cases':[]}
for n in (3,6,10):
    a=la.hilbert(n);b=a@np.ones(n)
    out['cases'].append({'n':n,'a':[float(x).hex() for x in a.ravel()],'b':[float(x).hex() for x in b]})
Path(__file__).with_name('hilbert_input.json').write_text(json.dumps(out,indent=2)+'\n')
