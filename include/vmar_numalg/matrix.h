#ifndef VMAR_NUMALG_MATRIX_H
#define VMAR_NUMALG_MATRIX_H
/* MP-F2-A: contrato operativo candidato, sin ABI estable; B/C reservados. */
#include "workspace.h"
#include "diagnostics.h"
vmar_na_status vmar_na_norm_frobenius(vmar_na_mat x, double *out);
vmar_na_status vmar_na_copy_mat(vmar_na_mat x, vmar_na_mat_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_transpose(vmar_na_mat x, vmar_na_mat_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_scale_mat(double alpha, vmar_na_mat x, vmar_na_mat_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_add_mat(vmar_na_mat x, vmar_na_mat y, vmar_na_mat_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_sub_mat(vmar_na_mat x, vmar_na_mat y, vmar_na_mat_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_outer(vmar_na_vec x, vmar_na_vec y, vmar_na_mat_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_gemv(vmar_na_mat a, vmar_na_vec x, vmar_na_vec_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_gemm(vmar_na_mat a, vmar_na_mat b, vmar_na_mat_mut out, vmar_na_workspace w);
#endif
