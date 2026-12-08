#ifndef VMAR_NUMALG_SPECTRAL_CONTRACT_H
#define VMAR_NUMALG_SPECTRAL_CONTRACT_H
#include "numalg_linear_contract.h"
/* Candidate only; no stable ABI or implementations. */
typedef enum { VMAR_NAC_OK=0, VMAR_NAC_ERR_ARGUMENT, VMAR_NAC_ERR_DIMENSION, VMAR_NAC_ERR_CAPACITY, VMAR_NAC_ERR_ALIAS, VMAR_NAC_ERR_WORKSPACE, VMAR_NAC_ERR_NONFINITE, VMAR_NAC_ERR_RANGE, VMAR_NAC_ERR_ENV, VMAR_NAC_ERR_ZERO_PIVOT, VMAR_NAC_ERR_NOT_SYMMETRIC, VMAR_NAC_ERR_NOT_POSDEF, VMAR_NAC_ERR_RANK_POLICY, VMAR_NAC_ERR_NUMERICAL, VMAR_NAC_ERR_NO_CONVERGENCE } vmar_nac_status;
typedef struct { double rotation_rtol; size_t max_sweeps; } vmar_nac_config;
typedef struct { size_t sweeps; double reconstruction, orthogonality_left, orthogonality_right; uint32_t available,warnings; } vmar_nac_quality;
typedef enum { VMAR_NAC_COL=0, VMAR_NAC_ROW=1, VMAR_NAC_LEFT_NULL=2, VMAR_NAC_RIGHT_NULL=3 } vmar_nac_space;
vmar_nac_status vmar_nac_workspace_required(size_t m,size_t n,size_t p,size_t *doubles,size_t *indices);
vmar_nac_status vmar_nac_eigh(vmar_na_mat a,vmar_nac_config config,vmar_na_vec_mut eigenvalues,vmar_na_mat_mut q,vmar_nac_quality *quality,vmar_nab_workspace w);
vmar_nac_status vmar_nac_svd(vmar_na_mat a,vmar_nac_config config,vmar_na_mat_mut u,vmar_na_vec_mut sigma,vmar_na_mat_mut vt,vmar_nac_quality *quality,vmar_nab_workspace w);
vmar_nac_status vmar_nac_rank(vmar_na_vec sigma,vmar_nab_rank_policy policy,vmar_nab_rank_info *out);
vmar_nac_status vmar_nac_pinv(vmar_na_mat u,vmar_na_vec sigma,vmar_na_mat vt,vmar_nab_rank_policy policy,vmar_na_mat_mut out,vmar_nab_workspace w);
vmar_nac_status vmar_nac_lstsq(vmar_na_mat u,vmar_na_vec sigma,vmar_na_mat vt,vmar_nab_rank_policy policy,vmar_na_mat b,vmar_na_mat_mut x,vmar_nab_workspace w);
vmar_nac_status vmar_nac_project(vmar_na_mat u,vmar_na_vec sigma,vmar_na_mat vt,vmar_nab_rank_policy policy,vmar_nac_space space,vmar_na_mat b,vmar_na_mat_mut out,vmar_nab_workspace w);
vmar_nac_status vmar_nac_basis(vmar_na_mat u,vmar_na_vec sigma,vmar_na_mat vt,vmar_nab_rank_policy policy,vmar_nac_space space,vmar_na_mat_mut basis,vmar_nab_workspace w);
vmar_nac_status vmar_nac_tikhonov(vmar_na_mat u,vmar_na_vec sigma,vmar_na_mat vt,double lambda,vmar_na_mat b,vmar_na_mat_mut x,vmar_nab_workspace w);
#endif
