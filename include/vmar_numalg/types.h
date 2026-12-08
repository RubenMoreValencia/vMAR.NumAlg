#ifndef VMAR_NUMALG_TYPES_H
#define VMAR_NUMALG_TYPES_H
/* MP-F2-A-HF1 + B + C: contrato operativo candidato, sin ABI estable. */
#include <stddef.h>
#include <stdint.h>
typedef struct { const double *data; size_t length, stride, capacity; } vmar_na_vec;
typedef struct { double *data; size_t length, stride, capacity; } vmar_na_vec_mut;
typedef struct { const double *data; size_t rows, cols, row_stride, col_stride, capacity; } vmar_na_mat;
typedef struct { double *data; size_t rows, cols, row_stride, col_stride, capacity; } vmar_na_mat_mut;
typedef struct { const size_t *data; size_t length, capacity; } vmar_na_perm;
typedef struct { size_t *data; size_t length, capacity; } vmar_na_perm_mut;
typedef struct { double atol, rtol; } vmar_na_rank_policy;
typedef struct { size_t rank; double threshold; } vmar_na_rank_info;
typedef struct { double eta_target, rcond_warn; size_t max_iterations; } vmar_na_refine_config;
typedef struct { int sign; double logabs; } vmar_na_logdet;
typedef enum { VMAR_NA_LOWER=0, VMAR_NA_UPPER=1 } vmar_na_triangle;
typedef enum { VMAR_NA_NO_TRANS=0, VMAR_NA_TRANS=1 } vmar_na_transpose_mode;
typedef struct { double rotation_rtol; size_t max_sweeps; } vmar_na_spectral_config;
typedef enum { VMAR_NA_COL=0, VMAR_NA_ROW=1, VMAR_NA_LEFT_NULL=2, VMAR_NA_RIGHT_NULL=3 } vmar_na_space;
#endif
