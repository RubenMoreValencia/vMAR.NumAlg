#ifndef VMAR_NUMALG_CONTRACT_H
#define VMAR_NUMALG_CONTRACT_H
/* NA-F1-A candidate only. No implementations, no stable ABI. */
#include <stddef.h>
typedef enum { VMAR_NA_OK=0, VMAR_NA_ERR_ARGUMENT, VMAR_NA_ERR_DIMENSION,
 VMAR_NA_ERR_CAPACITY, VMAR_NA_ERR_ALIAS, VMAR_NA_ERR_WORKSPACE,
 VMAR_NA_ERR_NONFINITE, VMAR_NA_ERR_RANGE, VMAR_NA_ERR_ENV } vmar_na_status;
typedef struct { const double *data; size_t length, stride, capacity; } vmar_na_vec;
typedef struct { double *data; size_t length, stride, capacity; } vmar_na_vec_mut;
typedef struct { const double *data; size_t rows, cols, row_stride, col_stride, capacity; } vmar_na_mat;
typedef struct { double *data; size_t rows, cols, row_stride, col_stride, capacity; } vmar_na_mat_mut;
typedef struct { double *data; size_t capacity; } vmar_na_workspace;
vmar_na_status vmar_na_workspace_required(size_t rows, size_t cols, size_t *doubles);
vmar_na_status vmar_na_dot(vmar_na_vec x, vmar_na_vec y, double *out);
vmar_na_status vmar_na_norm_l1(vmar_na_vec x, double *out);
vmar_na_status vmar_na_norm_l2(vmar_na_vec x, double *out);
vmar_na_status vmar_na_norm_linf(vmar_na_vec x, double *out);
vmar_na_status vmar_na_distance_l2(vmar_na_vec x, vmar_na_vec y, double *out);
vmar_na_status vmar_na_norm_frobenius(vmar_na_mat x, double *out);
vmar_na_status vmar_na_copy_vec(vmar_na_vec x, vmar_na_vec_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_copy_mat(vmar_na_mat x, vmar_na_mat_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_transpose(vmar_na_mat x, vmar_na_mat_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_scale_vec(double alpha, vmar_na_vec x, vmar_na_vec_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_scale_mat(double alpha, vmar_na_mat x, vmar_na_mat_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_add_vec(vmar_na_vec x, vmar_na_vec y, vmar_na_vec_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_sub_vec(vmar_na_vec x, vmar_na_vec y, vmar_na_vec_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_add_mat(vmar_na_mat x, vmar_na_mat y, vmar_na_mat_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_sub_mat(vmar_na_mat x, vmar_na_mat y, vmar_na_mat_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_axpy(double alpha, vmar_na_vec x, vmar_na_vec y, vmar_na_vec_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_outer(vmar_na_vec x, vmar_na_vec y, vmar_na_mat_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_gemv(vmar_na_mat a, vmar_na_vec x, vmar_na_vec_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_gemm(vmar_na_mat a, vmar_na_mat b, vmar_na_mat_mut out, vmar_na_workspace w);
#endif
