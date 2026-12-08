#include "b_common.h"
/* Verify full announced bounds and each independently undersized workspace.
   Actual scratch is allocated by the caller with exactly the advertised sizes. */
typedef struct {double mat[16],tau[4],scalar;size_t perm[4];vmar_na_quality quality;vmar_na_logdet det;} outputs;
#define VERIFY(id,m,n,p,expr) do{size_t d=0,i=0;if(vmar_nab_workspace_required(m,n,p,&d,&i)!=OK)return 1;double *r=malloc(d*sizeof *r);size_t *z=malloc(i*sizeof *z);if(!r||!z){free(r);free(z);return 1;}vmar_na_work w={W(r,d),z,i};memset(&o,0,sizeof o);TEST(id " full",(expr)==OK);unsigned char old[sizeof o];memcpy(old,&o,sizeof o);w.real.capacity=d-1;TEST(id " short-real",(expr)==VMAR_NA_ERR_WORKSPACE&&memcmp(old,&o,sizeof o)==0);w.real.capacity=d;w.index_capacity=i-1;TEST(id " short-index",(expr)==VMAR_NA_ERR_WORKSPACE&&memcmp(old,&o,sizeof o)==0);free(r);free(z);}while(0)
int main(void){double a[]={4,1,1,3},b[]={6,7},lu[4],l[4],tall[]={1,0,1,1,1,2},qr[6],tau[2],rhs[]={1,2,2},v[]={1,2};size_t p[2],qp[2];outputs o;if(vmar_nab_lu(M(a,2,2),MO(lu,2,2),PO(p,2),BW)!=OK||vmar_nab_cholesky(M(a,2,2),MO(l,2,2),BW)!=OK||vmar_nab_qrcp(M(tall,3,2),MO(qr,3,2),VO(tau,2),PO(qp,2),BW)!=OK)return 1;
 VERIFY("W-tri",2,2,1,vmar_nab_tri_solve(M(l,2,2),VMAR_NA_LOWER,0,VMAR_NA_NO_TRANS,M(b,2,1),MO(o.mat,2,1),w));
 VERIFY("W-lu",2,2,1,vmar_nab_lu(M(a,2,2),MO(o.mat,2,2),PO(o.perm,2),w));
 VERIFY("W-lusolve",2,2,1,vmar_nab_lu_solve(M(lu,2,2),P(p,2),M(b,2,1),MO(o.mat,2,1),w));
 VERIFY("W-qr",3,2,1,vmar_nab_qrcp(M(tall,3,2),MO(o.mat,3,2),VO(o.tau,2),PO(o.perm,2),w));
 VERIFY("W-qform",3,2,1,vmar_nab_qr_form_q(M(qr,3,2),V(tau,2),MO(o.mat,3,2),w));
 VERIFY("W-chol",2,2,1,vmar_nab_cholesky(M(a,2,2),MO(o.mat,2,2),w));
 VERIFY("W-cholsolve",2,2,1,vmar_nab_cholesky_solve(M(l,2,2),M(b,2,1),MO(o.mat,2,1),w));
 VERIFY("W-ls",3,2,1,vmar_nab_lstsq(M(qr,3,2),V(tau,2),P(qp,2),RP,M(rhs,3,1),MO(o.mat,2,1),w));
 VERIFY("W-project",3,2,1,vmar_nab_project(M(qr,3,2),V(tau,2),RP,M(rhs,3,1),MO(o.mat,3,1),w));
 VERIFY("W-det",2,2,1,vmar_nab_lu_logdet(M(lu,2,2),P(p,2),&o.det,w));
 VERIFY("W-cond",2,2,1,vmar_nab_lu_rcond_inf(M(a,2,2),M(lu,2,2),P(p,2),&o.scalar,w));
 VERIFY("W-quality",2,2,1,vmar_nab_solution_quality(M(a,2,2),V(v,2),V(b,2),&o.quality,w));
 VERIFY("W-refine",2,2,1,vmar_nab_lu_refine(M(a,2,2),M(lu,2,2),P(p,2),V(b,2),V(v,2),(vmar_na_refine_config){0,0,2},VO(o.mat,2),&o.quality,w));
 return finish();}
