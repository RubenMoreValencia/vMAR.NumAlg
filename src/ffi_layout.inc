case 1: /* workspace_required */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(0,0,0,0,0,0,1); st=vmar_na_workspace_required(m,n,&wd); pc=0; break;
case 2: /* dot */
    if (n!=1||p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(m,m,0,0,0,0,1);  pc=0; break;
case 3: /* norm_l1 */
    if (n!=1||p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(m,0,0,0,0,0,1);  pc=0; break;
case 4: /* norm_l2 */
    if (n!=1||p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(m,0,0,0,0,0,1);  pc=0; break;
case 5: /* norm_linf */
    if (n!=1||p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(m,0,0,0,0,0,1);  pc=0; break;
case 6: /* distance_l2 */
    if (n!=1||p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(m,m,0,0,0,0,1);  pc=0; break;
case 7: /* copy_vec */
    if (n!=1||p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(m,0,0,0,0,0,m); wd=(size_t)z[6]; pc=0; break;
case 8: /* scale_vec */
    if (n!=1||p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(m,0,0,0,0,1,m); wd=(size_t)z[6]; pc=0; break;
case 9: /* add_vec */
    if (n!=1||p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(m,m,0,0,0,0,m); wd=(size_t)z[6]; pc=0; break;
case 10: /* sub_vec */
    if (n!=1||p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(m,m,0,0,0,0,m); wd=(size_t)z[6]; pc=0; break;
case 11: /* axpy */
    if (n!=1||p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(m,m,0,0,0,1,m); wd=(size_t)z[6]; pc=0; break;
case 12: /* norm_frobenius */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,0,0,0,0,0,1);  pc=0; break;
case 13: /* copy_mat */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,0,0,0,0,0,mn); wd=(size_t)z[6]; pc=0; break;
case 14: /* transpose */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,0,0,0,0,0,mn); wd=(size_t)z[6]; pc=0; break;
case 15: /* scale_mat */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,0,0,0,0,1,mn); wd=(size_t)z[6]; pc=0; break;
case 16: /* add_mat */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,mn,0,0,0,0,mn); wd=(size_t)z[6]; pc=0; break;
case 17: /* sub_mat */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,mn,0,0,0,0,mn); wd=(size_t)z[6]; pc=0; break;
case 18: /* outer */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(m,n,0,0,0,0,mn); wd=(size_t)z[6]; pc=0; break;
case 19: /* gemv */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,n,0,0,0,0,m); wd=(size_t)z[6]; pc=0; break;
case 20: /* gemm */
    if (space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,np,0,0,0,0,mp); wd=(size_t)z[6]; pc=0; break;
case 21: /* linear_workspace_required */
    if (space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(0,0,0,0,0,0,2); st=vmar_nab_workspace_required(m,n,p,&wd,&wi); pc=0; break;
case 22: /* tri_solve */
    if (m!=n||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,mp,0,0,0,3,mp); st=vmar_nab_workspace_required(m,n,p,&wd,&wi); pc=0; break;
case 23: /* lu */
    if (p!=1||m!=n||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,0,0,0,0,0,mn+m); st=vmar_nab_workspace_required(m,n,1,&wd,&wi); pc=m; break;
case 24: /* lu_solve */
    if (m!=n||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,m,mp,0,0,0,mp); st=vmar_nab_workspace_required(m,n,p,&wd,&wi); pc=m; break;
case 25: /* qrcp */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,0,0,0,0,0,mn+k+n); st=vmar_nab_workspace_required(m,n,1,&wd,&wi); pc=n; break;
case 26: /* qr_form_q */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,k,0,0,0,0,mk); st=vmar_nab_workspace_required(m,n,1,&wd,&wi); pc=0; break;
case 27: /* qr_rank */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,0,0,0,0,2,2);  pc=0; break;
case 28: /* cholesky */
    if (p!=1||m!=n||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,0,0,0,0,0,mn); st=vmar_nab_workspace_required(m,n,1,&wd,&wi); pc=0; break;
case 29: /* cholesky_solve */
    if (m!=n||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,mp,0,0,0,0,mp); st=vmar_nab_workspace_required(m,n,p,&wd,&wi); pc=0; break;
case 30: /* qr_lstsq */
    if (space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,k,n,mp,0,2,np); st=vmar_nab_workspace_required(m,n,p,&wd,&wi); pc=n; break;
case 31: /* qr_project */
    if (space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,k,mp,0,0,2,mp); st=vmar_nab_workspace_required(m,n,p,&wd,&wi); pc=0; break;
case 32: /* lu_logdet */
    if (p!=1||m!=n||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,m,0,0,0,0,2); st=vmar_nab_workspace_required(m,n,1,&wd,&wi); pc=m; break;
case 33: /* lu_rcond_inf */
    if (p!=1||m!=n||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,mn,m,0,0,0,1); st=vmar_nab_workspace_required(m,n,1,&wd,&wi); pc=m; break;
case 34: /* solution_quality */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,n,m,0,0,0,6); st=vmar_nab_workspace_required(m,n,1,&wd,&wi); pc=0; break;
case 35: /* lu_refine */
    if (p!=1||m!=n||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,mn,m,m,m,3,m+6); st=vmar_nab_workspace_required(m,n,1,&wd,&wi); pc=m; break;
case 36: /* spectral_workspace_required */
    if (space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(0,0,0,0,0,0,2); st=vmar_nac_workspace_required(m,n,p,&wd,&wi); pc=0; break;
case 37: /* eigh */
    if (p!=1||m!=n||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,0,0,0,0,2,m+mn+8); st=vmar_nac_workspace_required(m,n,1,&wd,&wi); pc=0; break;
case 38: /* svd */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mn,0,0,0,0,2,mk+k+kn+8); st=vmar_nac_workspace_required(m,n,1,&wd,&wi); pc=0; break;
case 39: /* rank */
    if (n!=1||p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(m,0,0,0,0,2,2);  pc=0; break;
case 40: /* pinv */
    if (p!=1||space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mk,k,kn,0,0,2,mn); st=vmar_nac_workspace_required(m,n,1,&wd,&wi); pc=0; break;
case 41: /* lstsq */
    if (space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mk,k,kn,mp,0,2,np); st=vmar_nac_workspace_required(m,n,p,&wd,&wi); pc=0; break;
case 42: /* project */
    if (space<0||space>3) return VMAR_NA_ERR_DIMENSION;
    SET(mk,k,kn,hp,0,2,hp); st=vmar_nac_workspace_required(m,n,p,&wd,&wi); pc=0; break;
case 43: /* basis */
    if (p!=1||space<0||space>3) return VMAR_NA_ERR_DIMENSION;
    SET(mk,k,kn,0,0,2,hh); st=vmar_nac_workspace_required(m,n,1,&wd,&wi); pc=0; break;
case 44: /* tikhonov */
    if (space!=0) return VMAR_NA_ERR_DIMENSION;
    SET(mk,k,kn,mp,0,1,np); st=vmar_nac_workspace_required(m,n,p,&wd,&wi); pc=0; break;
