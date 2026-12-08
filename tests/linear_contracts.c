#include "b_common.h"
#define ERR_DIM VMAR_NA_ERR_DIMENSION
#define ERR_ARG VMAR_NA_ERR_ARGUMENT
#define ERR_CAP VMAR_NA_ERR_CAPACITY
#define ERR_ALIAS VMAR_NA_ERR_ALIAS
#define ERR_WS VMAR_NA_ERR_WORKSPACE
#define ERR_NF VMAR_NA_ERR_NONFINITE
#define ERR_RANGE VMAR_NA_ERR_RANGE
#define ERR_RANK VMAR_NA_ERR_RANK_POLICY
#define ERR_SPD VMAR_NA_ERR_NOT_POSDEF
#define ERR_SYM VMAR_NA_ERR_NOT_SYMMETRIC
#define T 1e-12
int main(void){double o[100]={0},f[100]={0},q[100]={0},tau[10]={0},b[]={4,7},a[]={0,2,1,3};size_t p[10]={0};vmar_na_quality quality={0};vmar_na_rank_info rank={0};vmar_na_logdet det={0};double rc=0;int s;
 fill77(o,100);TEST("BC01",vmar_nab_tri_solve(M(((double[]){1,0,2,0}),2,2),VMAR_NA_LOWER,0,VMAR_NA_NO_TRANS,M(b,2,1),MO(o,2,1),BW)==ZP&&all77(o,100));
 TEST("BC02",vmar_nab_tri_solve(M(((double[]){2,NAN,3,1}),2,2),VMAR_NA_LOWER,0,VMAR_NA_NO_TRANS,M(b,2,1),MO(o,2,1),BW)==OK&&o[0]==2&&o[1]==1);
 TEST("BC03",vmar_nab_tri_solve(M(((double[]){NAN,NAN,2,NAN}),2,2),VMAR_NA_LOWER,1,VMAR_NA_NO_TRANS,M(((double[]){1,3}),2,1),MO(o,2,1),BW)==OK&&o[0]==1&&o[1]==1);
 TEST("BC04",vmar_nab_tri_solve(M(((double[]){2,NAN,3,1}),2,2),VMAR_NA_LOWER,0,VMAR_NA_TRANS,M(((double[]){7,1}),2,1),MO(o,2,1),BW)==OK&&o[0]==2&&o[1]==1);
 TEST("BC05",vmar_nab_tri_solve(M(((double[]){2,0,3,1}),2,2),VMAR_NA_LOWER,0,VMAR_NA_NO_TRANS,M(((double[]){4,8,7,14}),2,2),MO(o,2,2),BW)==OK&&nearv(o,(double[]){2,4,1,2},4,T));
 TEST("BC06",vmar_nab_lu(M(a,2,2),MO(f,2,2),PO(p,2),BW)==OK&&p[0]==1&&p[1]==0);
 TEST("BC07",vmar_nab_lu(M(((double[]){1,2,-1,3}),2,2),MO(f,2,2),PO(p,2),BW)==OK&&p[0]==0);
 fill77(f,100);p[0]=p[1]=77;TEST("BC08",vmar_nab_lu(M(((double[]){1,2,2,4}),2,2),MO(f,2,2),PO(p,2),BW)==ZP&&all77(f,100)&&p[0]==77&&p[1]==77);
 double eye[]={1,0,0,1};TEST("BC09",vmar_nab_lu_solve(M(eye,2,2),P(((size_t[]){0,0}),2),M(b,2,1),MO(o,2,1),BW)==ERR_ARG);
 TEST("BC10",vmar_nab_lu_solve(M(eye,2,2),P(((size_t[]){0,2}),2),M(b,2,1),MO(o,2,1),BW)==ERR_ARG);
 double tall[]={1,2,3,4,5,7};s=vmar_nab_qrcp(M(tall,3,2),MO(f,3,2),VO(tau,2),PO(p,2),BW);if(s==OK)s=vmar_nab_qr_form_q(M(f,3,2),V(tau,2),MO(q,3,2),BW);TEST("BC11",s==OK&&qrerr(tall,f,q,p,3,2)<=T&&orth(q,3,2)<=T);
 s=vmar_nab_qrcp(M(tall,2,3),MO(f,2,3),VO(tau,2),PO(p,3),BW);if(s==OK)s=vmar_nab_qr_form_q(M(f,2,3),V(tau,2),MO(q,2,2),BW);TEST("BC12",s==OK&&qrerr(tall,f,q,p,2,3)<=T&&orth(q,2,2)<=T);
 TEST("BC13",vmar_nab_qrcp(M(eye,2,2),MO(f,2,2),VO(tau,2),PO(p,2),BW)==OK&&tau[0]==0&&tau[1]==0);
 TEST("BC14",vmar_nab_qrcp(M(((double[]){0,0,1,0}),2,2),MO(f,2,2),VO(tau,2),PO(p,2),BW)==OK&&f[3]==0);
 TEST("BC15",vmar_nab_qrcp(M(eye,2,2),MO(f,2,2),VO(tau,2),PO(p,2),BW)==OK&&p[0]==0);
 double extreme[]={1e200,0,0,1e-200};TEST("BC16",vmar_nab_qrcp(M(extreme,2,2),MO(f,2,2),VO(tau,2),PO(p,2),BW)==OK&&fabs(f[0])==1e200&&fabs(f[3])==1e-200);
 double dep[]={1,2,2,4,3,6};s=vmar_nab_qrcp(M(dep,3,2),MO(f,3,2),VO(tau,2),PO(p,2),BW);TEST("BC17",s==OK&&vmar_nab_qr_rank(M(f,3,2),RP,&rank)==OK&&rank.rank==1);
 fill77(o,100);TEST("BC18",s==OK&&vmar_nab_lstsq(M(f,3,2),V(tau,2),P(p,2),RP,M(((double[]){1,2,3}),3,1),MO(o,2,1),BW)==ERR_RANK&&all77(o,100));
 TEST("BC19",vmar_nab_lstsq(M(tall,2,3),V(tau,2),P(p,3),RP,M(b,2,1),MO(o,3,1),BW)==ERR_DIM);
 double design[]={1,0,1,1,1,2},y[]={1,2,2};s=vmar_nab_qrcp(M(design,3,2),MO(f,3,2),VO(tau,2),PO(p,2),BW);if(s==OK)s=vmar_nab_lstsq(M(f,3,2),V(tau,2),P(p,2),RP,M(y,3,1),MO(o,2,1),BW);double r0=y[0]-o[0],r1=y[1]-o[0]-o[1],r2=y[2]-o[0]-2*o[1];TEST("BC20",s==OK&&fabs(r0)+fabs(r1)+fabs(r2)>0&&fabs(r0+r1+r2)<=T&&fabs(r1+2*r2)<=T);
 TEST("BC21",vmar_nab_cholesky(M(((double[]){1,2,3,4}),2,2),MO(f,2,2),BW)==ERR_SYM);
 TEST("BC22",vmar_nab_cholesky(M(((double[]){1,2,2,1}),2,2),MO(f,2,2),BW)==ERR_SPD);
 TEST("BC23",vmar_nab_cholesky(M(((double[]){1,1,1,1}),2,2),MO(f,2,2),BW)==ERR_SPD);
 double big[]={1e200,0,0,1e200};TEST("BC24",vmar_nab_lu(M(big,2,2),MO(f,2,2),PO(p,2),BW)==OK&&vmar_nab_lu_logdet(M(f,2,2),P(p,2),&det,BW)==OK&&near(det.logabs,400*log(10),T));
 TEST("BC25",vmar_nab_lu(M(extreme,2,2),MO(f,2,2),PO(p,2),BW)==OK&&vmar_nab_lu_rcond_inf(M(extreme,2,2),M(f,2,2),P(p,2),&rc,BW)==OK&&rc==0);
 double d1[]={1,0,0,1e-12};TEST("BC25b representable",vmar_nab_lu(M(d1,2,2),MO(f,2,2),PO(p,2),BW)==OK&&vmar_nab_lu_rcond_inf(M(d1,2,2),M(f,2,2),P(p,2),&rc,BW)==OK&&fabs(rc/1e-12-1)<=T);
 double small[]={1e-200,0,0,1e-200};TEST("BC26",vmar_nab_lu(M(big,2,2),MO(f,2,2),PO(p,2),BW)==OK&&vmar_nab_lu_rcond_inf(M(big,2,2),M(f,2,2),P(p,2),&rc,BW)==OK&&near(rc,1,T)&&vmar_nab_lu(M(small,2,2),MO(f,2,2),PO(p,2),BW)==OK&&vmar_nab_lu_rcond_inf(M(small,2,2),M(f,2,2),P(p,2),&rc,BW)==OK&&near(rc,1,T));
 /* Half a minimum subnormal residual cannot be corrected in binary64. */
 double qmin=DBL_TRUE_MIN,half=.5,z=0;size_t pp=0;TEST("BC27",vmar_nab_lu_refine(M(&qmin,1,1),M(&qmin,1,1),P(&pp,1),V(&z,1),V(&half,1),(vmar_na_refine_config){0,0,2},VO(o,1),&quality,BW)==OK&&o[0]==.5&&quality.eta_inf==1&&quality.iterations==0&&(quality.warnings&VMAR_NA_WARN_STAGNATION));
 TEST("BC28",vmar_nab_lu_refine(M(eye,2,2),M(eye,2,2),P(((size_t[]){0,1}),2),V(b,2),V(((double[]){1,2}),2),(vmar_na_refine_config){0,0,0},VO(o,2),&quality,BW)==OK&&nearv(o,(double[]){1,2},2,0)&&quality.iterations==0&&(quality.warnings&VMAR_NA_WARN_BUDGET));
 s=vmar_nab_qrcp(M(design,3,2),MO(f,3,2),VO(tau,2),PO(p,2),BW);if(s==OK)s=vmar_nab_project(M(f,3,2),V(tau,2),RP,M(y,3,1),MO(o,3,1),BW);TEST("BC29",s==OK&&vmar_nab_project(M(f,3,2),V(tau,2),RP,M(o,3,1),MO(q,3,1),BW)==OK&&nearv(o,q,3,T));
 fill77(o,100);p[0]=p[1]=77;TEST("BC30",vmar_nab_lu(M(a,2,2),MO(o,2,2),PO(p,2),(vmar_na_work){W(scratch,1),indices,256})==ERR_WS&&all77(o,100)&&p[0]==77&&p[1]==77);
 TEST("BC31",vmar_nab_lu(M(a,2,2),MO(o,2,2),(vmar_na_perm_mut){(size_t*)o,2,2},BW)==ERR_ALIAS&&all77(o,100));
 size_t d=77,i=77;TEST("BC32",vmar_nab_workspace_required(SIZE_MAX,2,1,&d,&i)==ERR_CAP&&d==77&&i==77);
 TEST("BC33",vmar_nab_lu(M(a,2,2),(vmar_na_mat_mut){o,2,2,3,1,100},PO(p,2),BW)==OK&&o[2]==77&&o[5]==77);
 fill77(o,100);TEST("BC34",vmar_nab_lu(M(((double[]){NAN,0,0,1}),2,2),MO(o,2,2),PO(p,2),BW)==ERR_NF&&all77(o,100));
 p[0]=p[1]=77;TEST("BC35",vmar_nab_lu(M(((double[]){DBL_MAX,DBL_MAX,-DBL_MAX,DBL_MAX}),2,2),MO(o,2,2),PO(p,2),BW)==ERR_RANGE&&all77(o,100)&&p[0]==77&&p[1]==77);
 s=fegetround();if(fesetround(FE_DOWNWARD))return 1;vmar_na_status st=vmar_nab_workspace_required(2,2,1,&d,&i);if(fesetround(s))return 1;TEST("BC36",st==VMAR_NA_ERR_ENV&&d==77&&i==77);
 TEST("FF03 complete",vmar_nab_solution_quality(M(&qmin,1,1),V(&half,1),V(&z,1),&quality,BW)==OK&&quality.eta_inf==1&&quality.berr==1);
 TEST("FF04 equal threshold",vmar_nab_qr_rank(M(((double[]){1,0,0,.5}),2,2),(vmar_na_rank_policy){0,.5},&rank)==OK&&rank.rank==1);
 /* 1.5 * minsub rounds to 2*minsub; strict compare must still retain 2*minsub. */
 TEST("FF05 unrounded threshold",vmar_nab_qr_rank(M(((double[]){1.5,0,0,2*DBL_TRUE_MIN}),2,2),(vmar_na_rank_policy){0,DBL_TRUE_MIN},&rank)==OK&&rank.threshold==2*DBL_TRUE_MIN&&rank.rank==2);
 TEST("FF12 workspace B",vmar_nab_workspace_required(2,3,1,&d,&i)==OK&&d==248&&i==40);
 TEST("B-CHOL-SOLVE",vmar_nab_cholesky(M(((double[]){4,2,2,3}),2,2),MO(f,2,2),BW)==OK&&vmar_nab_cholesky_solve(M(f,2,2),M(((double[]){8,8}),2,1),MO(o,2,1),BW)==OK&&nearv(o,(double[]){1,2},2,T));
 TEST("B-CHOL-INACTIVE",vmar_nab_cholesky_solve(M(((double[]){2,NAN,1,1}),2,2),M(((double[]){8,6}),2,1),MO(o,2,1),BW)==OK&&nearv(o,(double[]){1,2},2,T));
 TEST("B-rank-invalid",vmar_nab_qr_rank(M(eye,2,2),(vmar_na_rank_policy){-1,0},&rank)==ERR_ARG);
 TEST("B-query-alias",vmar_nab_workspace_required(2,2,1,&d,&d)==ERR_ALIAS);
 TEST("B-quality-exact-cancellation",vmar_nab_solution_quality(M(((double[]){1e16,1}),1,2),V(((double[]){1,1}),2),V(((double[]){1e16}),1),&quality,BW)==OK&&quality.eta_inf>0&&quality.berr>0);
 /* Additional warning semantics and multi-output atomicity. */
 double dl[]={1,0,0,1e-12},db[]={1,1e-12},dx[]={1,1};size_t dp[]={0,1};
 TEST("B-refine ill-conditioned warning",vmar_nab_lu_refine(M(dl,2,2),M(dl,2,2),P(dp,2),V(db,2),V(dx,2),(vmar_na_refine_config){0,1e-10,0},VO(o,2),&quality,BW)==OK&&(quality.warnings&VMAR_NA_WARN_ILL_CONDITIONED)&&quality.eta_inf==0);
 double huge=DBL_MAX;TEST("B-refine correction range warning",vmar_nab_lu_refine(M(&qmin,1,1),M(&qmin,1,1),P(&pp,1),V(&huge,1),V(&z,1),(vmar_na_refine_config){0,0,3},VO(o,1),&quality,BW)==OK&&o[0]==0&&quality.eta_inf==1&&(quality.warnings&VMAR_NA_WARN_CORRECTION_RANGE));
 double zeros[]={0,0};TEST("B-refine rounded rcond warning",vmar_nab_lu_refine(M(extreme,2,2),M(extreme,2,2),P(dp,2),V(zeros,2),V(zeros,2),(vmar_na_refine_config){0,0,0},VO(o,2),&quality,BW)==OK&&(quality.available&VMAR_NA_HAS_RCOND)&&quality.rcond_inf==0&&(quality.warnings&VMAR_NA_WARN_RCOND_ROUNDED_ZERO));
 fill77(f,100);fill77(tau,10);p[0]=p[1]=77;
 TEST("B-QR range atomic",vmar_nab_qrcp(M(((double[]){DBL_MAX,0,DBL_MAX,1}),2,2),MO(f,2,2),VO(tau,2),PO(p,2),BW)==ERR_RANGE&&all77(f,100)&&all77(tau,10)&&p[0]==77&&p[1]==77);
 return finish();}
