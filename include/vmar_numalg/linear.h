#ifndef VMAR_NUMALG_LINEAR_H
#define VMAR_NUMALG_LINEAR_H
/* MP-F2-B: contrato operativo candidato, sin ABI estable. */
#include "workspace.h"
#include "diagnostics.h"
vmar_na_status vmar_nab_tri_solve(vmar_na_mat t,vmar_na_triangle triangle,int unit_diagonal,vmar_na_transpose_mode trans,vmar_na_mat b,vmar_na_mat_mut x,vmar_na_work w);
vmar_na_status vmar_nab_lu_solve(vmar_na_mat lu,vmar_na_perm perm,vmar_na_mat b,vmar_na_mat_mut x,vmar_na_work w);
vmar_na_status vmar_nab_cholesky_solve(vmar_na_mat l,vmar_na_mat b,vmar_na_mat_mut x,vmar_na_work w);
vmar_na_status vmar_nab_lstsq(vmar_na_mat qr,vmar_na_vec tau,vmar_na_perm perm,vmar_na_rank_policy policy,vmar_na_mat b,vmar_na_mat_mut x,vmar_na_work w);
vmar_na_status vmar_nab_project(vmar_na_mat qr,vmar_na_vec tau,vmar_na_rank_policy policy,vmar_na_mat b,vmar_na_mat_mut y,vmar_na_work w);
vmar_na_status vmar_nab_solution_quality(vmar_na_mat a,vmar_na_vec x,vmar_na_vec b,vmar_na_quality *out,vmar_na_work w);
vmar_na_status vmar_nab_lu_refine(vmar_na_mat a,vmar_na_mat lu,vmar_na_perm perm,vmar_na_vec b,vmar_na_vec initial,vmar_na_refine_config config,vmar_na_vec_mut x,vmar_na_quality *out,vmar_na_work w);
#endif
