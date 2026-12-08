#ifndef VMAR_NUMALG_VECTOR_H
#define VMAR_NUMALG_VECTOR_H
/* MP-F2-A: contrato operativo candidato, sin ABI estable; B/C reservados. */
#include "workspace.h"
#include "diagnostics.h"
vmar_na_status vmar_na_dot(vmar_na_vec x, vmar_na_vec y, double *out);
vmar_na_status vmar_na_norm_l1(vmar_na_vec x, double *out);
vmar_na_status vmar_na_norm_l2(vmar_na_vec x, double *out);
vmar_na_status vmar_na_norm_linf(vmar_na_vec x, double *out);
vmar_na_status vmar_na_distance_l2(vmar_na_vec x, vmar_na_vec y, double *out);
vmar_na_status vmar_na_copy_vec(vmar_na_vec x, vmar_na_vec_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_scale_vec(double alpha, vmar_na_vec x, vmar_na_vec_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_add_vec(vmar_na_vec x, vmar_na_vec y, vmar_na_vec_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_sub_vec(vmar_na_vec x, vmar_na_vec y, vmar_na_vec_mut out, vmar_na_workspace w);
vmar_na_status vmar_na_axpy(double alpha, vmar_na_vec x, vmar_na_vec y, vmar_na_vec_mut out, vmar_na_workspace w);
#endif
