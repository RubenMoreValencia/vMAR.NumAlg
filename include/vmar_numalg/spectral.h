#ifndef VMAR_NUMALG_SPECTRAL_H
#define VMAR_NUMALG_SPECTRAL_H
/* MP-F1-Final: contrato operativo candidato C, sin ABI estable. */
#include "workspace.h"
#include "diagnostics.h"
vmar_na_status vmar_nac_eigh(vmar_na_mat a,vmar_na_spectral_config config,vmar_na_vec_mut eigenvalues,vmar_na_mat_mut q,vmar_na_spectral_quality *quality,vmar_na_work w);
vmar_na_status vmar_nac_svd(vmar_na_mat a,vmar_na_spectral_config config,vmar_na_mat_mut u,vmar_na_vec_mut sigma,vmar_na_mat_mut vt,vmar_na_spectral_quality *quality,vmar_na_work w);
vmar_na_status vmar_nac_rank(vmar_na_vec sigma,vmar_na_rank_policy policy,vmar_na_rank_info *out);
vmar_na_status vmar_nac_pinv(vmar_na_mat u,vmar_na_vec sigma,vmar_na_mat vt,vmar_na_rank_policy policy,vmar_na_mat_mut out,vmar_na_work w);
vmar_na_status vmar_nac_lstsq(vmar_na_mat u,vmar_na_vec sigma,vmar_na_mat vt,vmar_na_rank_policy policy,vmar_na_mat b,vmar_na_mat_mut x,vmar_na_work w);
vmar_na_status vmar_nac_project(vmar_na_mat u,vmar_na_vec sigma,vmar_na_mat vt,vmar_na_rank_policy policy,vmar_na_space space,vmar_na_mat b,vmar_na_mat_mut out,vmar_na_work w);
vmar_na_status vmar_nac_basis(vmar_na_mat u,vmar_na_vec sigma,vmar_na_mat vt,vmar_na_rank_policy policy,vmar_na_space space,vmar_na_mat_mut basis,vmar_na_work w);
vmar_na_status vmar_nac_tikhonov(vmar_na_mat u,vmar_na_vec sigma,vmar_na_mat vt,double lambda,vmar_na_mat b,vmar_na_mat_mut x,vmar_na_work w);
#endif
