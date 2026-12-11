# vMAR.NumAlg — Scientific numerical algebra

**Version 1.3.0 | C23 · R · Python**

**NA-H01–04.** Real Schur, matrix exponential, continuous and discrete Sylvester and Lyapunov, stabilizing CARE and DARE. Row-major C23 API in include/vmar_numalg/dynamics.h. Use NumAlg.schur, expm, sylvester, lyapunov, care and dare or R na_dinamica. See [examples](examples/python/lqr.py) and [validation](docs/NA_H/Informe_1_3.md). Validation passed on macOS: 18/18 CTest Release, 18/18 ASan/UBSan, 73/73 Python tests, all eight R operations and R CMD check Status: OK. The NA-H oracle reported 186 numerical comparisons and 12 expected rejections. The local performance banks were skipped by configuration. See [macOS receipt](evidence/NA_H/acceptance_macos.md) and [full report](docs/NA_H/Informe_1_3.md). The R 1.2.0 tarball is historical.

**Historical 1.2.0 NA-AD-01:** native structured algebra without expanded blocks, first-order dual elementary functions, grouped tangent directions, LU reuse for differentiated solves, unpivoted economy QR, explicit resource queries. The original 44 operations and FFI v1 are preserved; the additive extension provides ten request identifiers through five additional exported symbols. Linux: 17/17 Release and sanitizer suites, 68 Python tests, 528 new independent checks, 1084 historical spectral contrasts. At n=128 with four RHS, observed 3.50× speedup in a differentiated solve and 73.18% lower accounted FFI buffers; a small n=8 case was slower. 256 MiB limit remains. The previously known two non-convergent requests remain explicit. macOS reproduction (author-provided logs, 8 December 2026): 17/17 Release and sanitizer suites, 68/68 Python tests, 528/528 new checks, 1084/1084 historical spectral contrasts, 52 public symbols and R CMD check Status: OK; 230 R–FFI values and 79 composition values matched bitwise. The n=128, p=4 differentiated solve improved from 77.792 to 19.981 ms (3.89×), with the same 73.18% accounted-buffer reduction. Colab remains unexecuted. No general reverse-mode AD, GPU or stiff integrator included. [Contract](docs/DIFERENCIAL_1_2.md) · [Evidence](docs/RESULTADOS_1_2_0.md).

```python
from vmar_numalg import NumAlg
na=NumAlg(); ad=na.differential()
print(ad.unary('sin',[.5,1.],[[1,0],[0,1]]))
print(ad.qr([[1,10],[2,3],[3,4]],diagnostics=True))
```

Run `sh scripts/validar_diferencial.sh` after the standard installed-engine validation. [C23](examples/differential.c), [Python](examples/python/diferencial.py), [R](examples/R/diferencial.R), [Colab](examples/NumAlg_1_2_0_Colab.ipynb).

Historical 1.1.0: Structured algebras: complex (including scalar polar coordinates), dual and split-complex; same real core and FFI. See [contract and evidence](docs/ESTRUCTURAS_1_1.md). The author reproduced the NA-CX-01 candidate on macOS: 16/16 native Release and sanitizer suites, 60 Python tests, 302/304 structured requests and R CMD check Status: OK. See [1.1.0 evidence](docs/RESULTADOS_1_1_0.md). Historical evidence below refers to 1.0.0.

Author: **Rubén Alexander More Valencia** — Universidad Nacional de Piura, Peru.

[Español](README.md) · [Scientific overview](docs/PRESENTACION.md) · [44-operation catalogue and examples](docs/API.md) · [Experimental results](docs/RESULTADOS_1_0_0.md) · [MIT license](LICENSE)

vMAR.NumAlg is a native C23 numerical algebra engine designed as reusable mathematical infrastructure for the vMAR ecosystem. It implements vector and matrix operations, linear factorization and solving, numerical diagnostics, symmetric eigensystems, economic SVD, pseudoinverses, subspaces and Tikhonov regularization. Its R and Python consumers call the same engine through a versioned flat-buffer FFI. BLAS, LAPACK, NumPy and SciPy are not runtime solvers of the engine; external numerical libraries serve as independent references.

The 44 mathematical operations (including three workspace queries) comprise 20 algebraic, 15 linear and 9 spectral operations. Three historical additional exported symbols define FFI v1.0.0; NA-AD-01 adds two native functions and three extension FFI symbols. The engine combines a dyadic exact accumulator, exact magnitude division for selected expressions and separate mantissa/exponent arithmetic for spectral transformations. Exact-rounding contracts apply to specified reductions and expressions, not every factorization or spectral transformation.

## Build and use

Use a C23-capable compiler, CMake >= 3.21 and a supported IEEE-754 binary64 environment. From the distribution root:

```sh
cmake -S . -B build -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure
cmake --install build --prefix "$PWD/stage"
```

External CMake consumers link `vmar::vmar_numalg` after `find_package(vmar_numalg CONFIG REQUIRED)`. See `examples/installed` and `examples/quickstart.c` for native examples with explicit workspace.

Python (>=3.10): install the pure-Python wheel into your chosen environment and point to the installed shared library. The wheel does not bundle the native engine.

```sh
python -m pip install --no-deps distribution/python/vmar_numalg-1.3.0-py3-none-any.whl
export VMAR_NUMALG_LIBRARY_PATH="$(find "$PWD/stage" -type f \( -name libvmar_numalg.so -o -name libvmar_numalg.dylib \) | head -n 1)"
python examples/python/todas_las_operaciones.py
```

```python
from vmar_numalg import NumAlg
na = NumAlg()
print(na.dot([1e16, 1, -1e16], [1, 1, 1]))  # 1.0
print(na.solve([[4, 1], [1, 3]], [7, -1]))  # [[2.0], [-1.0]]
F = na.svd([[1, 1, 0], [0, 0, 2]])
print(na.lstsq(F, [2, 4]))  # minimum-norm solution, approximately (1, 1, 2)
```

R (>=4.2): use `R CMD INSTALL bindings/R` with the library path configured, then:

```r
library(vmar.numalg)
motor <- na_abrir()
na_dot(motor, c(1e16, 1, -1e16), rep(1, 3))
na_solve(motor, matrix(c(4, 1, 1, 3), 2, byrow = TRUE), c(7, -1))
```

Use `scripts/validar_R.sh` after the native/Python validation for formal roxygen regeneration, package build, isolated installation, testthat, `R CMD check`, and differential tests. See the full Spanish README for the exact commands. The R high-level API uses one-based permutations, whereas the native and Python APIs use zero-based permutations. Both high-level solve interfaces return matrices, even for a single RHS vector. The [examples](examples/README.md) cover the complete operation catalogue.

## What version 1.0.0 achieves

The selected optimization materializes at most five active limbs for a temporary product instead of constructing a 134-limb temporary magnitude; the permanent exact accumulator retains its full capacity. Paired Linux measurements against the validated D-HF2 baseline found speedups of 4.05× for the 16,384-element dot product, 5.09× for the L2 norm, 3.35× for GEMM 128×128, 4.47× for QRCP 64×32 and 1.54× for SVD 32×32. Not every operation improved; the full CSVs preserve slower observations as well. These are self-comparisons on the measured cases, not general superiority claims over external libraries.

Linux evidence: all 16 CTest suites passed in Release, ASan/UBSan and the forced binary64-mantissa profile; 262,144 exact-accumulator transitions, 4,096 rounds, 2,521 square roots, 1,084 external spectral checks, 52 installed Python tests, 230 bitwise transport values and five scientific composition experiments (79 values) passed. See `evidence/Final_linux` for original records. The D-HF2 predecessor passed macOS and R CMD check with Status: OK. The author reproduced the unchanged optimized core on macOS with the NA-CX-01 candidate. Version 1.3.0 adds and validates the real Schur, matrix exponential, Sylvester, Lyapunov, CARE and DARE operations. macOS validation passed 18/18 CTest Release, 18/18 ASan/UBSan, 73/73 Python tests, all eight R operations and R CMD check Status: OK. See the [NA-H report](docs/NA_H/Informe_1_3.md).

## Scientific use and contracts

NumAlg can supply numerical infrastructure for differential-equation workflows, loss-Hessian analysis, inverse problems, and redundant Jacobians. The included experiments compose the engine with pinned EQUDIF and vMAR sources; they do not imply migration of all vMAR engines. Rank is policy-dependent; truncated pseudoinverses refer to the retained model. Tikhonov requires a positive parameter. Version 1.3.0 adds real Schur for general matrices. It does not expose complex Schur output directly or promise uniform forward accuracy for ill-conditioned spectra.

Native operations use explicit capacities and workspace. The FFI manages temporary allocation with a 256 MiB accounted-buffer ceiling (not a whole-process RSS limit). Consult `docs/FFI_V1.md`, the native contracts and `docs/API.md` for dimensions, factors, masks, errors and provenance. No silent solver fallback. Source signatures and FFI v1 are preserved; cross-compiler/platform binary ABI is not certified. Windows and physical ARM testing remain future work.

## Citation and evolution

More Valencia, R. A. (2026). *vMAR.NumAlg: Numerical Algebra for Dynamics, Control and Estimation (version 1.3.0)* [Software]. DSNeuralRNAS philosophy, Universidad Nacional de Piura. See `CITATION.cff`. MIT license; pinned source licenses remain in the composition experiments. Future improvements are released by version, not by reopening completed development stages. Version 1.3.0 is published on the existing GitHub repository main branch and tagged `v1.3.0`. The repository provides C23 sources, R and Python consumers, and the Python wheel. The R 1.2.0 tarball is historical. No CRAN or PyPI publication is asserted.

## Structured algebra quickstart (1.1.0)

```python
from vmar_numalg import NumAlg
na = NumAlg()
cx = na.structured("complex")
A = cx.cartesian([[1+1j, 0], [0, 2-1j]])
b = cx.cartesian([[3+1j], [1+3j]])
print(cx.solve(A, b).as_complex())
d = na.structured("dual")
x = d.pair([[3]], [[1]])
print(d.gemm(x, x))  # 9 + 6 epsilon
```

R users call `na_estructurada(motor, "complex")`; see [R examples](examples/R/estructuras.R). Direct C23 consumers build structured real blocks as in [structured.c](examples/structured.c). The original native signatures and FFI v1 are unchanged; the 1.2.0 extension adds native structured operations. Known limitation: the two `deficient9` requests do not converge; no fallback is used. [Contract](docs/ESTRUCTURAS_1_1.md) · [Evidence](docs/RESULTADOS_1_1_0.md).
