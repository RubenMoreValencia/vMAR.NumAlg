# vmar-numalg 1.3.0

NA-H01–04 is validated with the 1.3.0 native library. NumAlg adds schur, expm, sylvester, lyapunov, care and dare. Use discrete=True for discrete Sylvester or Lyapunov. Riccati returns X, K and quality for u = -Kx. Validation passed 73/73 Python tests and 186 numerical reference comparisons, with 12 expected input rejections.

Pure-Python consumer of the native vMAR.NumAlg C23 engine (FFI protocol 1.0.0 and additive NA-AD-01). Install the C23 engine with CMake first; this wheel does not bundle or emulate it. Set `VMAR_NUMALG_LIBRARY_PATH` to the absolute shared-library filename (or pass it to `NumAlg`). Python >=3.10. No NumPy dependency or fallback to external solvers.

```python
from vmar_numalg import NumAlg
na = NumAlg()
print(na.dot([1e16, 1, -1e16], [1, 1, 1]))  # 1.0
print(na.solve([[4, 1], [1, 3]], [7, -1]))
```

All 44 operations are available via high-level methods and `NumAlg.raw`. Matrices are lists of rows, permutations are zero-based, and solve-like methods return matrices for a vector or matrix RHS. Errors raise `NumAlgError` with `code`. The FFI accounts for a maximum of 256 MiB of declared buffers and temporary allocations, not whole-process memory. See the distribution's `README.md`, `docs/API.md` and `docs/FFI_V1.md` for installation, operation catalogue and contracts.

NA-CX-01 (historical 1.1.0): 60 installed-package tests; 230 values bitwise identical to direct C23; 79 composition values. Author: Rubén Alexander More Valencia. MIT.

NA-CX-01: structured adapter over the unchanged native 1.0.0 engine. See root docs/ESTRUCTURAS_1_1.md.

## NA-AD-01 (1.2.0)

`na.differential()` exposes native forward-mode primitives, multiple tangent planes,
linear solves with one reused LU, and unpivoted economy QR. `structured().gemm`
uses the new native kernels; `gemm_blocks` and `solve_blocks` explicitly retain
legacy comparison routes. Structured calls of 1.2.0 require a matching native
extension; old FFI v1 operations still use the original ABI. No reverse-mode AD,
GPU, or general differentiation of arbitrary Python code is included.

## Validation of 1.2.0

Linux and author-reported macOS runs passed 68/68 installed Python tests and 528/528 new independent contrasts. The historic FFI check matched 230 values bitwise; five scientific composition examples matched 79 values. See [1.2.0 evidence](../../docs/RESULTADOS_1_2_0.md). The 1.3.0 wheel and source package include the NA-H consumer methods.
