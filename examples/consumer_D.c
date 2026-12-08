#include <vmar_numalg/numalg.h>
#include <vmar_numalg/ffi.h>
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <math.h>
#include <float.h>
#define V(a,n) ((vmar_na_vec){a,n,1,n})
#define VO(a,n) ((vmar_na_vec_mut){a,n,1,n})
#define M(a,m,n) ((vmar_na_mat){a,m,n,n,1,(m)*(n)})
#define MO(a,m,n) ((vmar_na_mat_mut){a,m,n,n,1,(m)*(n)})
#define P(a,n) ((vmar_na_perm){a,n,n})
#define PO(a,n) ((vmar_na_perm_mut){a,n,n})
#define W ((vmar_na_work){{work,8192},index,512})
#define CFG ((vmar_na_spectral_config){8*0x1p-53,100})
#define POL ((vmar_na_rank_policy){0,1e-14})
#define GO(e) do{vmar_na_status st=(e);if(st!=VMAR_NA_OK){fprintf(stderr,"direct %s: %d\n",#e,(int)st);return 1;}}while(0)
static void putrank(double *o,vmar_na_rank_info q){o[0]=(double)q.rank;o[1]=q.threshold;}
static void putquality(double *o,vmar_na_quality q){o[0]=q.eta_inf;o[1]=q.berr;o[2]=q.rcond_inf;o[3]=q.available;o[4]=q.warnings;o[5]=(double)q.iterations;}
static void putspec(double *o,vmar_na_spectral_quality q){o[0]=(double)q.sweeps;o[1]=q.reconstruction;o[2]=q.orthogonality_left;o[3]=q.orthogonality_right;o[4]=q.residual_left;o[5]=q.residual_right;o[6]=q.available;o[7]=q.warnings;}
static size_t total,values;
static int compare(const char *id,const int32_t *req,const int32_t *sizes,const double *a,const double *b,const double *c,const double *d,const double *e,const double *params,double *actual,const double *expected,int csv){
 int32_t st=-1,z[7]={0};vmar_na_ffi_layout_v1(req,z,&st);
 if(st||memcmp(z,sizes,sizeof z)){fprintf(stderr,"%s layout mismatch %d\n",id,st);return 0;}
 vmar_na_ffi_run_v1(req,z,a,b,c,d,e,params,actual,&st);
 if(st){fprintf(stderr,"%s FFI error %d\n",id,st);return 0;}
 for(int32_t j=0;j<z[6];j++){
  uint64_t ex,ac;memcpy(&ex,expected+j,8);memcpy(&ac,actual+j,8);
  if(ex!=ac){fprintf(stderr,"%s index %d direct %.17g FFI %.17g\n",id,j,expected[j],actual[j]);return 0;}
  if(csv)printf("%s,%d,%016" PRIx64 "\n",id,j,ex);
 }
 if(!csv)printf("%s PASS\n",id);
 total++;values+=(size_t)z[6];return 1;
}
int main(int argc,char **argv){
 int csv=argc==2&&!strcmp(argv[1],"--csv");if(argc>2||(argc==2&&!csv))return 1;
 double work[8192];size_t index[512],pr[4],nd,ni;vmar_na_rank_info rk;vmar_na_quality qual;vmar_na_spectral_quality spec;vmar_na_logdet det;
 int32_t abi=0;vmar_na_ffi_abi_v1(&abi);if(abi!=VMAR_NA_FFI_ABI_V1)return 1;
 if(csv)puts("id,index,bits");
 #include "../tests/ffi_bank.inc"
 if(!csv)printf("%zu/%zu PASS: %zu values direct native vs FFI\n",total,total,values);
 return total==52?0:1;
}
