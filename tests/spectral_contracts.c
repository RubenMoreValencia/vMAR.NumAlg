#include "test_common.h"
#include <stdlib.h>
static double wd[10000];static size_t wi[1000];
#define CW ((vmar_na_work){{wd,10000},wi,1000})
#define CFG ((vmar_na_spectral_config){8*0x1p-53,100})
#define POL ((vmar_na_rank_policy){0,1e-14})
#define ST(v) ((v)==VMAR_NA_OK)
static int near(double a,double b){return fabs(a-b)<1e-12;}
static int arr(const double *a,const double*b,size_t n){for(size_t i=0;i<n;i++)if(!near(a[i],b[i]))return 0;return 1;}
static int quality(vmar_na_spectral_quality q){return q.reconstruction<1e-12&&q.orthogonality_left<1e-12&&q.orthogonality_right<1e-12&&q.residual_left<1e-12&&q.residual_right<1e-12;}
int main(void){double a[12]={0},u[12],s[4],v[12],x[16],b[12],q[16],z[16];vmar_na_spectral_quality d;vmar_na_rank_info ri;vmar_na_status st;
 a[1]=1;TEST("CTC01",vmar_nac_eigh(M(a,2,2),CFG,VO(s,2),MO(q,2,2),&d,CW)==VMAR_NA_ERR_NOT_SYMMETRIC);
 memset(a,0,sizeof a);TEST("CTC02",ST(vmar_nac_eigh(M(a,3,3),CFG,VO(s,3),MO(q,3,3),&d,CW))&&quality(d)&&d.sweeps==0&&arr(s,(double[]){0,0,0},3));
 memcpy(a,(double[]){2,1,0,1,2,0,0,0,3},9*sizeof(double));st=vmar_nac_eigh(M(a,3,3),CFG,VO(s,3),MO(q,3,3),&d,CW);TEST("CTC03",ST(st)&&quality(d)&&arr(s,(double[]){1,3,3},3)&&near(q[1]*q[4]+q[2]*q[5],.5));
 for(size_t i=0;i<3;i++)s[i]=77;
 for(size_t i=0;i<9;i++)q[i]=77;
 memset(&d,0x5a,sizeof d);unsigned char before[sizeof d];memcpy(before,&d,sizeof d);TEST("CTC04",vmar_nac_eigh(M(a,3,3),((vmar_na_spectral_config){1e-15,0}),VO(s,3),MO(q,3,3),&d,CW)==VMAR_NA_ERR_NO_CONVERGENCE&&all77(s,3)&&all77(q,9)&&memcmp(before,&d,sizeof d)==0);
 memcpy(a,(double[]){1,2,3,4,5,7},6*sizeof(double));TEST("CTC05",ST(vmar_nac_svd(M(a,3,2),CFG,MO(u,3,2),VO(s,2),MO(v,2,2),&d,CW))&&quality(d));
 TEST("CTC06",ST(vmar_nac_svd(M(a,2,3),CFG,MO(u,2,2),VO(s,2),MO(v,2,3),&d,CW))&&quality(d));
 memset(a,0,sizeof a);TEST("CTC07",ST(vmar_nac_svd(M(a,4,2),CFG,MO(u,4,2),VO(s,2),MO(v,2,2),&d,CW))&&quality(d)&&s[0]==0&&s[1]==0);
 memcpy(a,(double[]){1,2,2,4,3,6},6*sizeof(double));TEST("CTC08",ST(vmar_nac_svd(M(a,3,2),CFG,MO(u,3,2),VO(s,2),MO(v,2,2),&d,CW))&&quality(d)&&near(s[0],sqrt(70))&&s[1]<1e-12);
 memcpy(a,(double[]){1e200,0,0,1e-200},4*sizeof(double));TEST("CTC09",ST(vmar_nac_svd(M(a,2,2),CFG,MO(u,2,2),VO(s,2),MO(v,2,2),&d,CW))&&fabs(s[0]/1e200-1)<1e-12&&fabs(s[1]/1e-200-1)<1e-12&&quality(d));
 a[0]=DBL_MAX;a[1]=DBL_MAX;TEST("CTC10",vmar_nac_svd(M(a,1,2),CFG,MO(u,1,1),VO(s,1),MO(v,1,2),&d,CW)==VMAR_NA_ERR_RANGE);
 memcpy(a,(double[]){1,0,0,DBL_TRUE_MIN},4*sizeof(double));TEST("CTC11",ST(vmar_nac_svd(M(a,2,2),CFG,MO(u,2,2),VO(s,2),MO(v,2,2),&d,CW))&&s[1]==DBL_TRUE_MIN&&quality(d));
 memcpy(a,(double[]){1,2,3,4},4*sizeof(double));for(size_t i=0;i<4;i++)u[i]=v[i]=77;for(size_t i=0;i<2;i++)s[i]=77;memcpy(&d,before,sizeof d);TEST("CTC12",vmar_nac_svd(M(a,2,2),((vmar_na_spectral_config){1e-15,0}),MO(u,2,2),VO(s,2),MO(v,2,2),&d,CW)==VMAR_NA_ERR_NO_CONVERGENCE&&all77(u,4)&&all77(v,4)&&all77(s,2)&&memcmp(before,&d,sizeof d)==0);
 s[0]=1;s[1]=.5;TEST("CTC13",ST(vmar_nac_rank(V(s,2),((vmar_na_rank_policy){0,.5}),&ri))&&ri.rank==1);s[0]=s[1]=0;TEST("CTC14",ST(vmar_nac_rank(V(s,2),POL,&ri))&&ri.rank==0);s[1]=1;TEST("CTC15",vmar_nac_rank(V(s,2),POL,&ri)==VMAR_NA_ERR_ARGUMENT);s[1]=-1;TEST("CTC16",vmar_nac_rank(V(s,2),POL,&ri)==VMAR_NA_ERR_ARGUMENT);s[1]=0;TEST("CTC17",vmar_nac_rank(V(s,2),((vmar_na_rank_policy){0,-1}),&ri)==VMAR_NA_ERR_ARGUMENT);
 memcpy(u,(double[]){1,0,0,1},4*sizeof(double));memcpy(v,u,4*sizeof(double));TEST("CTC18",ST(vmar_nac_pinv(M(u,2,2),V(s,2),M(v,2,2),POL,MO(x,2,2),CW))&&arr(x,(double[]){0,0,0,0},4));s[0]=2;s[1]=.001;TEST("CTC19",ST(vmar_nac_pinv(M(u,2,2),V(s,2),M(v,2,2),((vmar_na_rank_policy){.01,0}),MO(x,2,2),CW))&&arr(x,(double[]){.5,0,0,0},4));s[0]=DBL_TRUE_MIN;s[1]=0;for(size_t i=0;i<4;i++)x[i]=77;TEST("CTC20",vmar_nac_pinv(M(u,2,2),V(s,2),M(v,2,2),((vmar_na_rank_policy){0,0}),MO(x,2,2),CW)==VMAR_NA_ERR_RANGE&&all77(x,4));
 memcpy(a,(double[]){1,1,0,0,0,2},6*sizeof(double));st=vmar_nac_svd(M(a,2,3),CFG,MO(u,2,2),VO(s,2),MO(v,2,3),&d,CW);b[0]=2;b[1]=4;TEST("CTC21",ST(st)&&ST(vmar_nac_lstsq(M(u,2,2),V(s,2),M(v,2,3),POL,M(b,2,1),MO(x,3,1),CW))&&arr(x,(double[]){1,1,2},3));
 memcpy(b,(double[]){2,4,4,8},4*sizeof(double));TEST("CTC23",ST(vmar_nac_lstsq(M(u,2,2),V(s,2),M(v,2,3),POL,M(b,2,2),MO(x,3,2),CW))&&arr(x,(double[]){1,2,1,2,2,4},6));
 memcpy(b,(double[]){1,-1,0},3*sizeof(double));TEST("CTC24",ST(vmar_nac_project(M(u,2,2),V(s,2),M(v,2,3),POL,VMAR_NA_RIGHT_NULL,M(b,3,1),MO(x,3,1),CW))&&arr(x,b,3));
 TEST("CTC26",ST(vmar_nac_project(M(u,2,2),V(s,2),M(v,2,3),POL,VMAR_NA_RIGHT_NULL,M(x,3,1),MO(z,3,1),CW))&&arr(x,z,3));
 TEST("CTC29",ST(vmar_nac_basis(M(u,2,2),V(s,2),M(v,2,3),POL,VMAR_NA_RIGHT_NULL,MO(x,3,3),CW))&&near(fabs(x[0]),sqrt(.5))&&near(x[0]+x[3],0)&&x[1]==0&&x[2]==0&&x[4]==0&&x[5]==0&&x[7]==0&&x[8]==0);
 TEST("CTC28",ST(vmar_nac_basis(M(u,2,2),V(s,2),M(v,2,3),POL,VMAR_NA_LEFT_NULL,MO(x,2,2),CW))&&arr(x,(double[]){0,0,0,0},4));
 s[0]=s[1]=0;TEST("CTC27",ST(vmar_nac_basis(M(u,2,2),V(s,2),M(v,2,3),POL,VMAR_NA_RIGHT_NULL,MO(x,3,3),CW))&&arr(x,(double[]){1,0,0,0,1,0,0,0,1},9));
 memcpy(a,(double[]){1,2,2,4,3,6},6*sizeof(double));st=vmar_nac_svd(M(a,3,2),CFG,MO(u,3,2),VO(s,2),MO(v,2,2),&d,CW);memcpy(b,(double[]){1,0,1},3*sizeof(double));TEST("CTC22",ST(st)&&ST(vmar_nac_lstsq(M(u,3,2),V(s,2),M(v,2,2),POL,M(b,3,1),MO(x,2,1),CW))&&arr(x,(double[]){4./70,8./70},2));
 memcpy(b,(double[]){2,-1,0},3*sizeof(double));TEST("CTC25",ST(vmar_nac_project(M(u,3,2),V(s,2),M(v,2,2),POL,VMAR_NA_LEFT_NULL,M(b,3,1),MO(x,3,1),CW))&&arr(x,b,3));
 double one=1,tiny=DBL_TRUE_MIN,zero=0;TEST("CTC30",vmar_nac_tikhonov(M(&one,1,1),V(&tiny,1),M(&one,1,1),0,M(&tiny,1,1),MO(x,1,1),CW)==VMAR_NA_ERR_ARGUMENT);TEST("CTC31",vmar_nac_tikhonov(M(&one,1,1),V(&tiny,1),M(&one,1,1),-1,M(&tiny,1,1),MO(x,1,1),CW)==VMAR_NA_ERR_ARGUMENT);TEST("CTC32",ST(vmar_nac_tikhonov(M(&one,1,1),V(&tiny,1),M(&one,1,1),tiny,M(&tiny,1,1),MO(x,1,1),CW))&&x[0]==.5);TEST("CTC33",ST(vmar_nac_tikhonov(M(&one,1,1),V(&zero,1),M(&one,1,1),tiny,M(&one,1,1),MO(x,1,1),CW))&&x[0]==0);
 memcpy(a,(double[]){2,1,1,2},4*sizeof(double));a[0]=NAN;TEST("CTC34",vmar_nac_eigh(M(a,2,2),CFG,VO(s,2),MO(q,2,2),&d,CW)==VMAR_NA_ERR_NONFINITE);a[0]=2;TEST("CTC35",vmar_nac_eigh(((vmar_na_mat){a,2,2,1,1,4}),CFG,VO(s,2),MO(q,2,2),&d,CW)==VMAR_NA_ERR_DIMENSION);TEST("CTC36",vmar_nac_eigh(((vmar_na_mat){a,2,2,2,1,3}),CFG,VO(s,2),MO(q,2,2),&d,CW)==VMAR_NA_ERR_CAPACITY);TEST("CTC37",vmar_nac_eigh(M(a,2,2),CFG,VO(s,2),MO(a,2,2),&d,CW)==VMAR_NA_ERR_ALIAS);TEST("CTC38",vmar_nac_eigh(M(a,2,2),CFG,VO(s,2),MO(q,2,2),&d,((vmar_na_work){{wd,1},wi,1000}))==VMAR_NA_ERR_WORKSPACE);for(size_t i=0;i<8;i++)q[i]=77;TEST("CTC39",ST(vmar_nac_eigh(M(a,2,2),CFG,VO(s,2),((vmar_na_mat_mut){q,2,2,4,1,8}),&d,CW))&&q[2]==77&&q[3]==77&&q[6]==77&&q[7]==77);
 memcpy(a,(double[]){DBL_MAX,DBL_MAX,DBL_MAX,DBL_MAX},4*sizeof(double));for(size_t i=0;i<4;i++)u[i]=v[i]=77;for(size_t i=0;i<2;i++)s[i]=77;memcpy(&d,before,sizeof d);TEST("CTC40",vmar_nac_svd(M(a,2,2),CFG,MO(u,2,2),VO(s,2),MO(v,2,2),&d,CW)==VMAR_NA_ERR_RANGE&&all77(u,4)&&all77(v,4)&&all77(s,2)&&memcmp(before,&d,sizeof d)==0);
 size_t nd=77,ni=77;TEST("CTC41",vmar_nac_workspace_required(SIZE_MAX,2,1,&nd,&ni)==VMAR_NA_ERR_CAPACITY&&nd==77&&ni==77);int old=fegetround();int rc=fesetround(FE_UPWARD);st=vmar_nac_rank(V(s,2),POL,&ri);fesetround(old);TEST("CTC42",rc==0&&st==VMAR_NA_ERR_ENV);
 /* FF05: exact threshold q/2 rounds to zero, but q is retained. */
 s[0]=DBL_TRUE_MIN;s[1]=0;TEST("FF05",ST(vmar_nac_rank(V(s,2),((vmar_na_rank_policy){0,.5}),&ri))&&ri.rank==1&&ri.threshold==0);
 double above=nextafter(1.0,2.0);s[0]=above;s[1]=1;TEST("FF05-exact-boundary",ST(vmar_nac_rank(V(s,2),((vmar_na_rank_policy){0,1-0x1p-52}),&ri))&&ri.rank==2&&ri.threshold==1);
 TEST("FF13",ST(vmar_nac_workspace_required(2,3,1,&nd,&ni))&&nd==16*(4+9+6+2+3)+64*6+128&&ni==8*6+32);
 TEST("FF08",ST(vmar_nac_tikhonov(M(&one,1,1),V(&tiny,1),M(&one,1,1),tiny,M(&tiny,1,1),MO(x,1,1),CW))&&x[0]==.5);
 return finish();}
