case 1: /* workspace_required */
    st=vmar_na_workspace_required(m,n,&wd); if(!st)o[0]=(double)wd; break;
case 2: /* dot */
    st=vmar_na_dot(V(a,m),V(b,m),o); break;
case 3: /* norm_l1 */
    st=vmar_na_norm_l1(V(a,m),o); break;
case 4: /* norm_l2 */
    st=vmar_na_norm_l2(V(a,m),o); break;
case 5: /* norm_linf */
    st=vmar_na_norm_linf(V(a,m),o); break;
case 6: /* distance_l2 */
    st=vmar_na_distance_l2(V(a,m),V(b,m),o); break;
case 7: /* copy_vec */
    st=vmar_na_copy_vec(V(a,m),VO(o,m),w.real); break;
case 8: /* scale_vec */
    st=vmar_na_scale_vec(params[0],V(a,m),VO(o,m),w.real); break;
case 9: /* add_vec */
    st=vmar_na_add_vec(V(a,m),V(b,m),VO(o,m),w.real); break;
case 10: /* sub_vec */
    st=vmar_na_sub_vec(V(a,m),V(b,m),VO(o,m),w.real); break;
case 11: /* axpy */
    st=vmar_na_axpy(params[0],V(a,m),V(b,m),VO(o,m),w.real); break;
case 12: /* norm_frobenius */
    st=vmar_na_norm_frobenius(M(a,m,n),o); break;
case 13: /* copy_mat */
    st=vmar_na_copy_mat(M(a,m,n),MO(o,m,n),w.real); break;
case 14: /* transpose */
    st=vmar_na_transpose(M(a,m,n),MO(o,n,m),w.real); break;
case 15: /* scale_mat */
    st=vmar_na_scale_mat(params[0],M(a,m,n),MO(o,m,n),w.real); break;
case 16: /* add_mat */
    st=vmar_na_add_mat(M(a,m,n),M(b,m,n),MO(o,m,n),w.real); break;
case 17: /* sub_mat */
    st=vmar_na_sub_mat(M(a,m,n),M(b,m,n),MO(o,m,n),w.real); break;
case 18: /* outer */
    st=vmar_na_outer(V(a,m),V(b,n),MO(o,m,n),w.real); break;
case 19: /* gemv */
    st=vmar_na_gemv(M(a,m,n),V(b,n),VO(o,m),w.real); break;
case 20: /* gemm */
    st=vmar_na_gemm(M(a,m,n),M(b,n,p),MO(o,m,p),w.real); break;
case 21: /* linear_workspace_required */
    st=vmar_nab_workspace_required(m,n,p,&wd,&wi); if(!st){o[0]=(double)wd;o[1]=(double)wi;} break;
case 22: /* tri_solve */
    if(!flag(params[0])||!flag(params[1])||!flag(params[2])){st=1;break;} st=vmar_nab_tri_solve(M(a,m,n),(vmar_na_triangle)params[0],(int)params[1],(vmar_na_transpose_mode)params[2],M(b,m,p),MO(o,m,p),w); break;
case 23: /* lu */
    st=vmar_nab_lu(M(a,m,n),MO(o,m,n),PO(perm,m),w); if(!st) for(size_t j=0;j<m;j++)o[mn+j]=(double)perm[j]; break;
case 24: /* lu_solve */
    if(!decode_perm(b,m,perm)){st=1;break;} st=vmar_nab_lu_solve(M(a,m,n),P(perm,m),M(c,m,p),MO(o,m,p),w); break;
case 25: /* qrcp */
    st=vmar_nab_qrcp(M(a,m,n),MO(o,m,n),VO(o+mn,k),PO(perm,n),w); if(!st)for(size_t j=0;j<n;j++)o[mn+k+j]=(double)perm[j]; break;
case 26: /* qr_form_q */
    st=vmar_nab_qr_form_q(M(a,m,n),V(b,k),MO(o,m,k),w); break;
case 27: /* qr_rank */
    st=vmar_nab_qr_rank(M(a,m,n),policy,&rank); if(!st)rankout(o,rank); break;
case 28: /* cholesky */
    st=vmar_nab_cholesky(M(a,m,n),MO(o,m,n),w); break;
case 29: /* cholesky_solve */
    st=vmar_nab_cholesky_solve(M(a,m,n),M(b,m,p),MO(o,m,p),w); break;
case 30: /* qr_lstsq */
    if(!decode_perm(c,n,perm)){st=1;break;} st=vmar_nab_lstsq(M(a,m,n),V(b,k),P(perm,n),policy,M(d,m,p),MO(o,n,p),w); break;
case 31: /* qr_project */
    st=vmar_nab_project(M(a,m,n),V(b,k),policy,M(c,m,p),MO(o,m,p),w); break;
case 32: /* lu_logdet */
    if(!decode_perm(b,m,perm)){st=1;break;} st=vmar_nab_lu_logdet(M(a,m,n),P(perm,m),&det,w); if(!st){o[0]=det.sign;o[1]=det.logabs;} break;
case 33: /* lu_rcond_inf */
    if(!decode_perm(c,m,perm)){st=1;break;} st=vmar_nab_lu_rcond_inf(M(a,m,n),M(b,m,n),P(perm,m),o,w); break;
case 34: /* solution_quality */
    st=vmar_nab_solution_quality(M(a,m,n),V(b,n),V(c,m),&quality,w); if(!st)qualityout(o,quality); break;
case 35: /* lu_refine */
    if(!decode_perm(c,m,perm)||!count(params[2])){st=1;break;} st=vmar_nab_lu_refine(M(a,m,n),M(b,m,n),P(perm,m),V(d,m),V(e,m),(vmar_na_refine_config){params[0],params[1],(size_t)params[2]},VO(o,m),&quality,w); if(!st)qualityout(o+m,quality); break;
case 36: /* spectral_workspace_required */
    st=vmar_nac_workspace_required(m,n,p,&wd,&wi); if(!st){o[0]=(double)wd;o[1]=(double)wi;} break;
case 37: /* eigh */
    if(!count(params[1])){st=1;break;} st=vmar_nac_eigh(M(a,m,n),(vmar_na_spectral_config){params[0],(size_t)params[1]},VO(o,m),MO(o+m,m,n),&spectral,w); if(!st)spectralout(o+m+mn,spectral); break;
case 38: /* svd */
    if(!count(params[1])){st=1;break;} st=vmar_nac_svd(M(a,m,n),(vmar_na_spectral_config){params[0],(size_t)params[1]},MO(o,m,k),VO(o+mk,k),MO(o+mk+k,k,n),&spectral,w); if(!st)spectralout(o+mk+k+kn,spectral); break;
case 39: /* rank */
    st=vmar_nac_rank(V(a,m),policy,&rank); if(!st)rankout(o,rank); break;
case 40: /* pinv */
    st=vmar_nac_pinv(M(a,m,k),V(b,k),M(c,k,n),policy,MO(o,n,m),w); break;
case 41: /* lstsq */
    st=vmar_nac_lstsq(M(a,m,k),V(b,k),M(c,k,n),policy,M(d,m,p),MO(o,n,p),w); break;
case 42: /* project */
    st=vmar_nac_project(M(a,m,k),V(b,k),M(c,k,n),policy,(vmar_na_space)space,M(d,h,p),MO(o,h,p),w); break;
case 43: /* basis */
    st=vmar_nac_basis(M(a,m,k),V(b,k),M(c,k,n),policy,(vmar_na_space)space,MO(o,h,h),w); break;
case 44: /* tikhonov */
    st=vmar_nac_tikhonov(M(a,m,k),V(b,k),M(c,k,n),params[0],M(d,m,p),MO(o,n,p),w); break;
