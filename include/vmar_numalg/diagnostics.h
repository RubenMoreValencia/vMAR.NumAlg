#ifndef VMAR_NUMALG_DIAGNOSTICS_H
#define VMAR_NUMALG_DIAGNOSTICS_H
/* MP-F2-A-HF1 + B + C: contrato operativo candidato, sin ABI estable. */
#include "types.h"
/* Availability bits: 0 means not evaluated, numeric field initialized to +0. */
#define VMAR_NA_HAS_ETA UINT32_C(1)
#define VMAR_NA_HAS_BERR UINT32_C(2)
#define VMAR_NA_HAS_RCOND UINT32_C(4)
#define VMAR_NA_HAS_RECONSTRUCTION UINT32_C(8)
#define VMAR_NA_HAS_ORTH_LEFT UINT32_C(16)
#define VMAR_NA_HAS_ORTH_RIGHT UINT32_C(32)
#define VMAR_NA_HAS_RESIDUAL_LEFT UINT32_C(64)
#define VMAR_NA_HAS_RESIDUAL_RIGHT UINT32_C(128)
#define VMAR_NA_WARN_ILL_CONDITIONED UINT32_C(1)
#define VMAR_NA_WARN_STAGNATION UINT32_C(2)
#define VMAR_NA_WARN_BUDGET UINT32_C(4)
#define VMAR_NA_WARN_CORRECTION_RANGE UINT32_C(8)
#define VMAR_NA_WARN_RCOND_ROUNDED_ZERO UINT32_C(16)
typedef struct { double eta_inf,berr,rcond_inf; uint32_t available,warnings; size_t iterations; } vmar_na_quality;
typedef struct { size_t sweeps; double reconstruction,orthogonality_left,orthogonality_right,residual_left,residual_right; uint32_t available,warnings; } vmar_na_spectral_quality;
#endif
