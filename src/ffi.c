#include <vmar_numalg/numalg.h>
#include <vmar_numalg/ffi.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>
#include <stdint.h>
/* Resource ceiling covers declared payloads and allocations, not process RSS. */
#define LIMIT_BYTES UINT64_C(268435456)
_Static_assert(sizeof(int)==sizeof(int32_t), "R .C requires 32-bit int");
_Static_assert(sizeof(double)==8, "binary64 storage required");
#define V(a,n) ((vmar_na_vec){a,n,1,n})
#define VO(a,n) ((vmar_na_vec_mut){a,n,1,n})
#define M(a,m,n) ((vmar_na_mat){a,m,n,n,1,(m)*(n)})
#define MO(a,m,n) ((vmar_na_mat_mut){a,m,n,n,1,(m)*(n)})
#define P(a,n) ((vmar_na_perm){a,n,n})
#define PO(a,n) ((vmar_na_perm_mut){a,n,n})
typedef struct { int32_t z[7]; size_t wd,wi,pc; } ffi_plan;
static int32_t plan(const int32_t *r,ffi_plan *res){
 if(!r||!res)return VMAR_NA_ERR_ARGUMENT;
 if(r[0]<1||r[0]>44)return VMAR_NA_ERR_ARGUMENT;
 if(r[1]<1||r[2]<1||r[3]<1)return VMAR_NA_ERR_DIMENSION;
 /* Restrict to 64-bit-sized safe products even if compiled on 32-bit. */
 uint64_t m=(uint64_t)r[1],n=(uint64_t)r[2],p=(uint64_t)r[3],k=m<n?m:n;
 int32_t space=r[4];uint64_t h=(space==0||space==2)?m:n;
 uint64_t mn=m*n,mp=m*p,np=n*p,mk=m*k,kn=k*n,hp=h*p,hh=h*h;
 /* All individual products are bounded by INT32_MAX²; reject overlarge
  * dimensions before sums (also prevents size_t conversion overflow). */
 if(m>LIMIT_BYTES/8||n>LIMIT_BYTES/8||p>LIMIT_BYTES/8||mn>LIMIT_BYTES/8||mp>LIMIT_BYTES/8||np>LIMIT_BYTES/8||(hh>LIMIT_BYTES/8 && r[0]==43))return VMAR_NA_FFI_ERR_LIMIT;
 uint64_t z[7]={0};size_t wd=0,wi=0,pc=0;int32_t st=0;
 #define SET(a,b,c,d,e,f,g) do{z[0]=(a);z[1]=(b);z[2]=(c);z[3]=(d);z[4]=(e);z[5]=(f);z[6]=(g);}while(0)
 switch(r[0]){
 #include "ffi_layout.inc"
 default:return VMAR_NA_ERR_ARGUMENT;
 }
 #undef SET
 if(st)return st;
 if(wd>LIMIT_BYTES/8||wi>LIMIT_BYTES/sizeof(size_t)||pc>LIMIT_BYTES/sizeof(size_t))return VMAR_NA_FFI_ERR_LIMIT;
 uint64_t bytes=(uint64_t)wd*8+((uint64_t)wi+pc)*sizeof(size_t)+z[6]*8; /* stage output twice */
 for(size_t j=0;j<7;j++){if(z[j]>INT32_MAX||z[j]>LIMIT_BYTES/8)return VMAR_NA_FFI_ERR_LIMIT;bytes+=z[j]*8;}
 if(bytes>LIMIT_BYTES)return VMAR_NA_FFI_ERR_LIMIT;
 for(size_t j=0;j<7;j++)res->z[j]=(int32_t)z[j];
 res->wd=wd;res->wi=wi;res->pc=pc;return 0;
}
void vmar_na_ffi_abi_v1(int32_t *abi){if(abi)*abi=VMAR_NA_FFI_ABI_V1;}
void vmar_na_ffi_layout_v1(const int32_t *request,int32_t *sizes,int32_t *status){
 if(!status)return;
 ffi_plan f;*status=(!sizes)?VMAR_NA_ERR_ARGUMENT:plan(request,&f);
 if(!*status)memcpy(sizes,f.z,sizeof f.z);
}
static int overlap_bytes(const void *x,size_t nx,const void *y,size_t ny){
 if(!nx||!ny)return 0;
 uintptr_t a=(uintptr_t)x,b=(uintptr_t)y;
 if(nx>UINTPTR_MAX-a||ny>UINTPTR_MAX-b)return 1;
 return a<b+ny&&b<a+nx;
}
static int flag(double x){return x==0||x==1;}
static int count(double x){return isfinite(x)&&x>=0&&x<=INT32_MAX&&floor(x)==x;}
static int decode_perm(const double *x,size_t n,size_t *p){for(size_t j=0;j<n;j++){if(!count(x[j])||x[j]>=(double)n)return 0;p[j]=(size_t)x[j];}return 1;}
static void rankout(double *o,vmar_na_rank_info q){o[0]=(double)q.rank;o[1]=q.threshold;}
static void qualityout(double *o,vmar_na_quality q){o[0]=q.eta_inf;o[1]=q.berr;o[2]=q.rcond_inf;o[3]=q.available;o[4]=q.warnings;o[5]=(double)q.iterations;}
static void spectralout(double *o,vmar_na_spectral_quality q){o[0]=(double)q.sweeps;o[1]=q.reconstruction;o[2]=q.orthogonality_left;o[3]=q.orthogonality_right;o[4]=q.residual_left;o[5]=q.residual_right;o[6]=q.available;o[7]=q.warnings;}
void vmar_na_ffi_run_v1(const int32_t *request,const int32_t *sizes,const double *a,const double *b,const double *c,const double *d,const double *e,const double *params,double *out,int32_t *status){
 if(!status)return;
 ffi_plan f;int32_t st=plan(request,&f);if(st){*status=st;return;}
 if(!sizes||!out){*status=VMAR_NA_ERR_ARGUMENT;return;}
 if(memcmp(sizes,f.z,sizeof f.z)){*status=VMAR_NA_ERR_CAPACITY;return;}
 const double *inputs[]={a,b,c,d,e,params};size_t bytes=(size_t)f.z[6]*sizeof(double);
 for(size_t j=0;j<6;j++)if(f.z[j]){
   if(!inputs[j]){*status=VMAR_NA_ERR_ARGUMENT;return;}
   if(overlap_bytes(out,bytes,inputs[j],(size_t)f.z[j]*sizeof(double))){*status=VMAR_NA_ERR_ALIAS;return;}
 }
 if(overlap_bytes(out,bytes,request,5*sizeof(int32_t))||overlap_bytes(out,bytes,sizes,7*sizeof(int32_t))){*status=VMAR_NA_ERR_ALIAS;return;}
 if(request[0]==1||request[0]==21||request[0]==36){f.wd=0;f.wi=0;}
 double *o=malloc(bytes),*real=f.wd?malloc(f.wd*sizeof(double)):NULL;
 size_t *index=f.wi?malloc(f.wi*sizeof(size_t)):NULL,*perm=f.pc?malloc(f.pc*sizeof(size_t)):NULL;
 if(!o||(f.wd&&!real)||(f.wi&&!index)||(f.pc&&!perm)){st=VMAR_NA_FFI_ERR_ALLOC;goto done;}
 size_t m=(size_t)request[1],n=(size_t)request[2],p=(size_t)request[3],k=m<n?m:n,mn=m*n,mk=m*k,kn=k*n,wd=0,wi=0;
 int32_t space=request[4];size_t h=(space==0||space==2)?m:n;
 vmar_na_work w={{real,f.wd},index,f.wi};
 vmar_na_rank_policy policy={0,0};if(f.z[5]>=2)policy=(vmar_na_rank_policy){params[0],params[1]};
 vmar_na_rank_info rank;vmar_na_quality quality;vmar_na_spectral_quality spectral;vmar_na_logdet det;
 switch(request[0]){
 #include "ffi_run.inc"
 default:st=VMAR_NA_ERR_ARGUMENT;break;
 }
 if(!st)memcpy(out,o,bytes);
 done:free(o);free(real);free(index);free(perm);*status=st;
}
