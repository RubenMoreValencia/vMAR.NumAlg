#ifndef VMAR_NUMALG_FACTORIZATION_H
#define VMAR_NUMALG_FACTORIZATION_H
/* MP-F2-B: contrato operativo candidato, sin ABI estable. */
#include "workspace.h"
#include "diagnostics.h"
vmar_na_status vmar_nab_lu(vmar_na_mat a,vmar_na_mat_mut lu,vmar_na_perm_mut perm,vmar_na_work w);
vmar_na_status vmar_nab_qrcp(vmar_na_mat a,vmar_na_mat_mut qr,vmar_na_vec_mut tau,vmar_na_perm_mut perm,vmar_na_work w);
vmar_na_status vmar_nab_qr_form_q(vmar_na_mat qr,vmar_na_vec tau,vmar_na_mat_mut q,vmar_na_work w);
vmar_na_status vmar_nab_qr_rank(vmar_na_mat qr,vmar_na_rank_policy policy,vmar_na_rank_info *out);
vmar_na_status vmar_nab_cholesky(vmar_na_mat a,vmar_na_mat_mut l,vmar_na_work w);
vmar_na_status vmar_nab_lu_logdet(vmar_na_mat lu,vmar_na_perm perm,vmar_na_logdet *out,vmar_na_work w);
vmar_na_status vmar_nab_lu_rcond_inf(vmar_na_mat a,vmar_na_mat lu,vmar_na_perm perm,double *out,vmar_na_work w);
#endif
