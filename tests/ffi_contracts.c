#include "test_common.h"
#include <vmar_numalg/ffi.h>
#include <limits.h>
static int32_t run(const int32_t r[5],const double *a,const double *b,const double *c,const double *d,const double *e,const double *params,double *out){
 int32_t z[7],s=-1;vmar_na_ffi_layout_v1(r,z,&s);if(s)return s;
 vmar_na_ffi_run_v1(r,z,a,b,c,d,e,params,out,&s);return s;
}
#define R(op,m,n,p,space) ((int32_t[]){op,m,n,p,space})
static int fail_layout(const int32_t *r,int32_t expected){int32_t z[7]={77,77,77,77,77,77,77},s=-1;vmar_na_ffi_layout_v1(r,z,&s);return s==expected&&memcmp(z,(int32_t[]){77,77,77,77,77,77,77},sizeof z)==0;}
static int fail_run(const int32_t *r,const double *a,const double *b,const double *c,const double *d,const double *e,const double *params,int32_t expected){double out[64];for(size_t j=0;j<64;j++)out[j]=77;int32_t s=run(r,a,b,c,d,e,params,out);if(s!=expected){fprintf(stderr,"op %d expected %d got %d\n",r[0],expected,s);return 0;}return all77(out,64);}
int main(void){
 int32_t abi=0,z[7],s=-1;double a[]={1,2},b[]={3,4},out[4]={77,77,77,77};
 vmar_na_ffi_abi_v1(&abi);TEST("FD01",abi==10000);
 TEST("FD02",fail_layout(R(0,1,1,1,0),VMAR_NA_ERR_ARGUMENT));
 TEST("FD03",fail_layout(R(45,1,1,1,0),VMAR_NA_ERR_ARGUMENT));
 TEST("FD04",fail_layout(R(2,0,1,1,0),VMAR_NA_ERR_DIMENSION));
 TEST("FD05",fail_layout(R(2,-1,1,1,0),VMAR_NA_ERR_DIMENSION));
 TEST("FD06",fail_layout(R(2,1,2,1,0),VMAR_NA_ERR_DIMENSION));
 TEST("FD07",fail_layout(R(23,2,3,1,0),VMAR_NA_ERR_DIMENSION));
 TEST("FD08",fail_layout(R(42,2,3,1,4),VMAR_NA_ERR_DIMENSION));
 TEST("FD09",fail_layout(R(2,2,1,1,1),VMAR_NA_ERR_DIMENSION));
 TEST("FD10",fail_layout(R(20,INT32_MAX,INT32_MAX,INT32_MAX,0),VMAR_NA_FFI_ERR_LIMIT));
 TEST("FD11",fail_layout(R(38,10000,10000,1,0),VMAR_NA_FFI_ERR_LIMIT));
 TEST("FD12",fail_layout(NULL,VMAR_NA_ERR_ARGUMENT));
 vmar_na_ffi_layout_v1(R(2,2,1,1,0),NULL,&s);TEST("FD13",s==VMAR_NA_ERR_ARGUMENT);
 vmar_na_ffi_layout_v1(R(2,2,1,1,0),z,&s);TEST("FD14",s==0&&memcmp(z,(int32_t[]){2,2,0,0,0,0,1},sizeof z)==0);
 z[0]=1;vmar_na_ffi_run_v1(R(2,2,1,1,0),z,a,b,NULL,NULL,NULL,NULL,out,&s);TEST("FD15",s==VMAR_NA_ERR_CAPACITY&&all77(out,4));
 z[0]=2;z[6]=2;vmar_na_ffi_run_v1(R(2,2,1,1,0),z,a,b,NULL,NULL,NULL,NULL,out,&s);TEST("FD16",s==VMAR_NA_ERR_CAPACITY&&all77(out,4));
 TEST("FD17",fail_run(R(2,2,1,1,0),a,NULL,NULL,NULL,NULL,NULL,VMAR_NA_ERR_ARGUMENT));
 TEST("FD18",fail_run(R(2,2,1,1,0),(double[]){NAN,1},b,NULL,NULL,NULL,NULL,VMAR_NA_ERR_NONFINITE));
 TEST("FD19",fail_run(R(8,2,1,1,0),a,NULL,NULL,NULL,NULL,(double[]){INFINITY},VMAR_NA_ERR_NONFINITE));
 TEST("FD20",fail_run(R(8,2,1,1,0),(double[]){1,DBL_MAX},NULL,NULL,NULL,NULL,(double[]){2},VMAR_NA_ERR_RANGE));
 TEST("FD21",fail_run(R(22,2,2,1,0),(double[]){2,0,0,3},b,NULL,NULL,NULL,(double[]){0,1.5,0},VMAR_NA_ERR_ARGUMENT));
 TEST("FD22",fail_run(R(24,2,2,1,0),(double[]){2,0,0,3},(double[]){.5,1},b,NULL,NULL,NULL,VMAR_NA_ERR_ARGUMENT));
 TEST("FD23",fail_run(R(24,2,2,1,0),(double[]){2,0,0,3},(double[]){0,2},b,NULL,NULL,NULL,VMAR_NA_ERR_ARGUMENT));
 TEST("FD24",fail_run(R(24,2,2,1,0),(double[]){2,0,0,3},(double[]){0,0},b,NULL,NULL,NULL,VMAR_NA_ERR_ARGUMENT));
 TEST("FD25",fail_run(R(23,2,2,1,0),(double[]){1,2,2,4},NULL,NULL,NULL,NULL,NULL,VMAR_NA_ERR_ZERO_PIVOT));
 TEST("FD26",fail_run(R(28,2,2,1,0),(double[]){1,2,0,1},NULL,NULL,NULL,NULL,NULL,VMAR_NA_ERR_NOT_SYMMETRIC));
 TEST("FD27",fail_run(R(28,2,2,1,0),(double[]){1,0,0,-1},NULL,NULL,NULL,NULL,NULL,VMAR_NA_ERR_NOT_POSDEF));
 TEST("FD28",fail_run(R(37,2,2,1,0),(double[]){1,2,0,1},NULL,NULL,NULL,NULL,(double[]){1e-14,100},VMAR_NA_ERR_NOT_SYMMETRIC));
 TEST("FD29",fail_run(R(37,2,2,1,0),(double[]){1,2,2,1},NULL,NULL,NULL,NULL,(double[]){1e-14,0},VMAR_NA_ERR_NO_CONVERGENCE));
 TEST("FD30",fail_run(R(38,2,2,1,0),(double[]){1,2,3,4},NULL,NULL,NULL,NULL,(double[]){1e-14,-1},VMAR_NA_ERR_ARGUMENT));
 TEST("FD31",fail_run(R(38,2,2,1,0),(double[]){1,2,3,4},NULL,NULL,NULL,NULL,(double[]){1e-14,INFINITY},VMAR_NA_ERR_ARGUMENT));
 TEST("FD32",fail_run(R(39,2,1,1,0),(double[]){1,2},NULL,NULL,NULL,NULL,(double[]){0,1e-14},VMAR_NA_ERR_ARGUMENT));
 TEST("FD33",fail_run(R(44,1,1,1,0),(double[]){1},(double[]){1},(double[]){1},(double[]){1},NULL,(double[]){0},VMAR_NA_ERR_ARGUMENT));
 TEST("FD34",fail_run(R(40,1,1,1,0),(double[]){1},(double[]){DBL_TRUE_MIN},(double[]){1},NULL,NULL,(double[]){0,0},VMAR_NA_ERR_RANGE));
 int old=fegetround();int rc=fesetround(FE_UPWARD);s=run(R(2,2,1,1,0),a,b,NULL,NULL,NULL,NULL,out);fesetround(old);TEST("FD35",rc==0&&s==VMAR_NA_ERR_ENV&&all77(out,4));
 vmar_na_ffi_layout_v1(R(2,2,1,1,0),z,&s);vmar_na_ffi_run_v1(R(2,2,1,1,0),z,a,b,NULL,NULL,NULL,NULL,a,&s);TEST("FD36",s==VMAR_NA_ERR_ALIAS&&a[0]==1&&a[1]==2);
 TEST("FD37",run(R(2,2,1,1,0),a,a,NULL,NULL,NULL,NULL,out)==0&&out[0]==5&&out[1]==77&&out[2]==77&&out[3]==77);
 out[0]=77;vmar_na_ffi_run_v1(R(2,2,1,1,0),NULL,a,b,NULL,NULL,NULL,NULL,out,&s);TEST("FD38",s==VMAR_NA_ERR_ARGUMENT&&all77(out,4));
 vmar_na_ffi_run_v1(R(2,2,1,1,0),z,a,b,NULL,NULL,NULL,NULL,NULL,&s);TEST("FD39",s==VMAR_NA_ERR_ARGUMENT);
 TEST("FD40",fail_run(R(38,1,2,1,0),(double[]){DBL_MAX,DBL_MAX},NULL,NULL,NULL,NULL,(double[]){1e-14,100},VMAR_NA_ERR_RANGE));
 return finish();
}
