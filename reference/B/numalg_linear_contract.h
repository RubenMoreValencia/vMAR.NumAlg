#ifndef VMAR_NUMALG_LINEAR_CONTRACT_H
#define VMAR_NUMALG_LINEAR_CONTRACT_H
#include "numalg_contract.h"
#include <stdint.h>
/* B candidate. No implementation or stable ABI. */
typedef enum { VMAR_NAB_OK=0, VMAR_NAB_ERR_ARGUMENT, VMAR_NAB_ERR_DIMENSION, VMAR_NAB_ERR_CAPACITY, VMAR_NAB_ERR_ALIAS, VMAR_NAB_ERR_WORKSPACE, VMAR_NAB_ERR_NONFINITE, VMAR_NAB_ERR_RANGE, VMAR_NAB_ERR_ENV, VMAR_NAB_ERR_ZERO_PIVOT, VMAR_NAB_ERR_NOT_SYMMETRIC, VMAR_NAB_ERR_NOT_POSDEF, VMAR_NAB_ERR_RANK_POLICY, VMAR_NAB_ERR_NUMERICAL } vmar_nab_status;
typedef struct {const size_t *data; size_t length,capacity;} vmar_nab_perm;
typedef struct {size_t *data; size_t length,capacity;} vmar_nab_perm_mut;
typedef struct {vmar_na_workspace real; size_t *index; size_t index_capacity;} vmar_nab_workspace;
typedef struct {double atol,rtol;} vmar_nab_rank_policy;
typedef struct {size_t rank; double threshold;} vmar_nab_rank_info;
typedef struct {double eta_inf,berr,rcond_inf; uint32_t available,warnings; size_t iterations;} vmar_nab_quality;
typedef struct {double eta_target,rcond_warn; size_t max_iterations;} vmar_nab_refine_config;
typedef struct {int sign; double logabs;} vmar_nab_logdet;
typedef enum {VMAR_NAB_LOWER=0,VMAR_NAB_UPPER=1} vmar_nab_triangle;
typedef enum {VMAR_NAB_NO_TRANS=0,VMAR_NAB_TRANS=1} vmar_nab_transpose;
/* Candidate common upper bound; m,n,p positive; capacities in elements. */
vmar_nab_status vmar_nab_workspace_required(size_t m,size_t n,size_t p,size_t *doubles,size_t *indices);
vmar_nab_status vmar_nab_tri_solve(vmar_na_mat t,vmar_nab_triangle triangle,int unit_diagonal,vmar_nab_transpose trans,vmar_na_mat b,vmar_na_mat_mut x,vmar_nab_workspace w);
vmar_nab_status vmar_nab_lu(vmar_na_mat a,vmar_na_mat_mut lu,vmar_nab_perm_mut perm,vmar_nab_workspace w);
vmar_nab_status vmar_nab_lu_solve(vmar_na_mat lu,vmar_nab_perm perm,vmar_na_mat b,vmar_na_mat_mut x,vmar_nab_workspace w);
vmar_nab_status vmar_nab_qrcp(vmar_na_mat a,vmar_na_mat_mut qr,vmar_na_vec_mut tau,vmar_nab_perm_mut perm,vmar_nab_workspace w);
vmar_nab_status vmar_nab_qr_form_q(vmar_na_mat qr,vmar_na_vec tau,vmar_na_mat_mut q,vmar_nab_workspace w);
vmar_nab_status vmar_nab_qr_rank(vmar_na_mat qr,vmar_nab_rank_policy policy,vmar_nab_rank_info *out);
vmar_nab_status vmar_nab_cholesky(vmar_na_mat a,vmar_na_mat_mut l,vmar_nab_workspace w);
vmar_nab_status vmar_nab_cholesky_solve(vmar_na_mat l,vmar_na_mat b,vmar_na_mat_mut x,vmar_nab_workspace w);
vmar_nab_status vmar_nab_lstsq(vmar_na_mat qr,vmar_na_vec tau,vmar_nab_perm perm,vmar_nab_rank_policy policy,vmar_na_mat b,vmar_na_mat_mut x,vmar_nab_workspace w);
vmar_nab_status vmar_nab_project(vmar_na_mat qr,vmar_na_vec tau,vmar_nab_rank_policy policy,vmar_na_mat b,vmar_na_mat_mut y,vmar_nab_workspace w);
vmar_nab_status vmar_nab_lu_logdet(vmar_na_mat lu,vmar_nab_perm perm,vmar_nab_logdet *out,vmar_nab_workspace w);
vmar_nab_status vmar_nab_lu_rcond_inf(vmar_na_mat a,vmar_na_mat lu,vmar_nab_perm perm,double *out,vmar_nab_workspace w);
vmar_nab_status vmar_nab_solution_quality(vmar_na_mat a,vmar_na_vec x,vmar_na_vec b,vmar_nab_quality *out,vmar_nab_workspace w);
vmar_nab_status vmar_nab_lu_refine(vmar_na_mat a,vmar_na_mat lu,vmar_nab_perm perm,vmar_na_vec b,vmar_na_vec initial,vmar_nab_refine_config config,vmar_na_vec_mut x,vmar_nab_quality *out,vmar_nab_workspace w);
#endif
