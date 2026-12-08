#include <vmar_numalg/numalg.h>
#include <vmar/curvature.h>
#include <vmar_equdif/equdif.h>
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <math.h>
#include "../benchmarks/hilbert_inputs.h"
#define M(a,m,n) ((vmar_na_mat){a,m,n,n,1,(m)*(n)})
#define MO(a,m,n) ((vmar_na_mat_mut){a,m,n,n,1,(m)*(n)})
#define V(a,n) ((vmar_na_vec){a,n,1,n})
#define VO(a,n) ((vmar_na_vec_mut){a,n,1,n})
#define P(a,n) ((vmar_na_perm){a,n,n})
#define PO(a,n) ((vmar_na_perm_mut){a,n,n})
#define GO(e) do{if((e)!=VMAR_NA_OK){fprintf(stderr,"NumAlg: %s\n",#e);return 1;}}while(0)
#define W ((vmar_na_work){{work,8192},idx,512})
#define CFG ((vmar_na_spectral_config){8*0x1p-53,100})
#define POL ((vmar_na_rank_policy){0,1e-14})
static void row(const char *id,const char *field,const double *x,size_t n){for(size_t i=0;i<n;i++){uint64_t bits;memcpy(&bits,x+i,8);printf("%s,%s,%zu,%016" PRIx64 ",%.17g\n",id,field,i,bits,x[i]);}}
static vmar_status loss(const double *t,size_t p,void *ctx,double *out){(void)ctx;if(p!=2)return VMAR_ERR_DIMENSION;*out=2*t[0]*t[0]+3*t[0]*t[1]+5*t[1]*t[1];return VMAR_OK;}
int main(void){
 double work[8192],a[100],lu[100],x[10],u[16],s[4],vt[16],q[16],tmp[16];size_t idx[512],perm[10];vmar_na_quality quality;vmar_na_spectral_quality sq;
 puts("case,field,index,bits,value");
 /* E01: actual EQUDIF trajectory plus independent NumAlg stencil. */
 double rhs[]={0,1,0,0,0},weights[5],y[5],coordinates[5],reported=0,center=0;
 for(size_t j=0;j<5;j++){double z=(double)j-2;a[j]=1;for(size_t i=1;i<5;i++)a[i*5+j]=a[(i-1)*5+j]*z;}
 GO(vmar_nab_lu(M(a,5,5),MO(lu,5,5),PO(perm,5),W));GO(vmar_nab_lu_solve(M(lu,5,5),P(perm,5),M(rhs,5,1),MO(weights,5,1),W));
 vmar_equdif_problem *problem=NULL;vmar_equdif_trajectory *tr=NULL;
 vmar_equdif_status es=vmar_equdif_problem_order_n("y'''+3*y''+3*y'+y=0","y(0)=1;y'(0)=-1;y''(0)=1",2,&problem);
 if(es==VMAR_EQUDIF_OK)es=vmar_equdif_integrate(problem,VMAR_EQUDIF_RK4_CLASSICAL,80,&tr);
 if(es!=VMAR_EQUDIF_OK){vmar_equdif_problem_free(problem);return 1;}
 for(uint64_t j=0;j<5;j++){double t,st[3];es=vmar_equdif_trajectory_state(tr,38+j,&t,st,3);if(es!=VMAR_EQUDIF_OK){vmar_equdif_trajectory_free(tr);vmar_equdif_problem_free(problem);return 1;}coordinates[j]=t;y[j]=st[0];if(j==2){center=t;reported=st[1];}}
 vmar_equdif_trajectory_free(tr);vmar_equdif_problem_free(problem);
 double derivative,h=.025;GO(vmar_na_dot(V(weights,5),V(y,5),&derivative));derivative/=h;
 double true_d=-exp(-center),error=fabs(derivative-true_d);
 const double refw[]={1./12,-8./12,0,8./12,-1./12};for(size_t j=0;j<5;j++)if(fabs(weights[j]-refw[j])>1e-12)return 1;
 if(error>1e-6||fabs(derivative-reported)>1e-6)return 1;
 row("E01","weights",weights,5);row("E01","coordinates",coordinates,5);row("E01","samples",y,5);row("E01","h",&h,1);row("E01","reported_derivative",&reported,1);row("E01","derivative",&derivative,1);row("E01","analytic_derivative",&true_d,1);row("E01","abs_error",&error,1);
 /* E02: actual experimental vMAR curvature routine at exact dyadic point. */
 double theta[]={.125,-.25},cw[6],hessian[4];vmar_curvature_report report;vmar_curvature_options config={0x1p-10,2,12};
 if(vmar_curvature_hessian(theta,2,loss,NULL,&config,cw,6,hessian,&report)!=VMAR_OK||report.loss_calls!=12)return 1;
 GO(vmar_nac_eigh(M(hessian,2,2),CFG,VO(s,2),MO(q,2,2),&sq,W));
 if(fabs(s[0]-(7-3*sqrt(2)))>1e-12||fabs(s[1]-(7+3*sqrt(2)))>1e-12)return 1;
 double calls=(double)report.loss_calls;row("E02","hessian",hessian,4);row("E02","eigenvalues",s,2);row("E02","loss_calls",&calls,1);row("E02","residual",&sq.residual_left,1);
 /* E03: same sealed Hilbert input as B. Confirmed states for budgets 0,1,8. */
 GO(vmar_nab_lu(M(h10,10,10),MO(lu,10,10),PO(perm,10),W));GO(vmar_nab_lu_solve(M(lu,10,10),P(perm,10),M(b10,10,1),MO(x,10,1),W));
 row("E03","initial",x,10);double prev=1;size_t budgets[]={0,1,8};
 for(size_t i=0;i<3;i++){GO(vmar_nab_lu_refine(M(h10,10,10),M(lu,10,10),P(perm,10),V(b10,10),V(x,10),(vmar_na_refine_config){0,0,budgets[i]},VO(tmp,10),&quality,W));if(quality.eta_inf>prev)return 1;prev=quality.eta_inf;char field[32];snprintf(field,sizeof field,"x%zu",budgets[i]);row("E03",field,tmp,10);double metrics[]={quality.eta_inf,quality.berr,quality.rcond_inf,(double)quality.iterations,(double)quality.available,(double)quality.warnings};snprintf(field,sizeof field,"quality%zu",budgets[i]);row("E03",field,metrics,6);}
 /* E04: redundant Jacobian with explicit null motion. */
 double J[]={1,1,0,0,0,2},b[]={2,4},z[]={1,-1,0};GO(vmar_nac_svd(M(J,2,3),CFG,MO(u,2,2),VO(s,2),MO(vt,2,3),&sq,W));GO(vmar_nac_lstsq(M(u,2,2),V(s,2),M(vt,2,3),POL,M(b,2,1),MO(x,3,1),W));GO(vmar_nac_project(M(u,2,2),V(s,2),M(vt,2,3),POL,VMAR_NA_RIGHT_NULL,M(z,3,1),MO(tmp,3,1),W));
 double target[]={1,1,2};for(size_t j=0;j<3;j++)if(fabs(x[j]-target[j])>1e-12||fabs(tmp[j]-z[j])>1e-12)return 1;
 row("E04","solution",x,3);row("E04","null_motion",tmp,3);
 /* E05: two opposite perturbations, frozen lambda; no adaptive selection. */
 double D[]={1,0,0,0,.01,0,0,0,.0001};GO(vmar_nac_svd(M(D,3,3),CFG,MO(u,3,3),VO(s,3),MO(vt,3,3),&sq,W));
 for(size_t i=0;i<2;i++){double noise=i?-.001:.001,rr[]={1,.01,.0001+noise};GO(vmar_nac_tikhonov(M(u,3,3),V(s,3),M(vt,3,3),.001,M(rr,3,1),MO(x,3,1),W));row("E05",i?"negative":"positive",x,3);}
 return 0;
}
