#include <vmar_numalg/numalg.h>
#include "exact.h"
#include <float.h>
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#define OK VMAR_NA_OK
#define ARG VMAR_NA_ERR_ARGUMENT
#define DIM VMAR_NA_ERR_DIMENSION
#define CAP VMAR_NA_ERR_CAPACITY
#define ALIAS VMAR_NA_ERR_ALIAS
#define WS VMAR_NA_ERR_WORKSPACE
#define NF VMAR_NA_ERR_NONFINITE
#define ENV VMAR_NA_ERR_ENV
#define CHECK(e) do{vmar_na_status st_=(e);if(st_!=OK)return st_;}while(0)
typedef struct {uintptr_t lo,hi;} span;
typedef struct {const double *p;size_t m,n,r,c,cap;} view;
static vmar_na_status env(void){if(sizeof(double)!=8||FLT_RADIX!=2||DBL_MANT_DIG!=53||DBL_MAX_EXP!=1024||DBL_MIN_EXP!=-1021||fegetround()!=FE_TONEAREST)return ENV;double one=1;uint64_t b;memcpy(&b,&one,8);if(b!=UINT64_C(0x3ff0000000000000))return ENV;volatile double tiny=DBL_TRUE_MIN,two=2,normal=DBL_MIN;volatile double p=tiny*two,q=normal/two;uint64_t pb,qb;double pp=p,qq=q;memcpy(&pb,&pp,8);memcpy(&qb,&qq,8);return pb==2&&qb==UINT64_C(0x8000000000000)?OK:ENV;}
static bool mul(size_t a,size_t b,size_t *c){if(b&&a>SIZE_MAX/b)return false;*c=a*b;return true;}
static bool plus(size_t a,size_t b,size_t *c){if(a>SIZE_MAX-b)return false;*c=a+b;return true;}
static size_t gcd(size_t a,size_t b){while(b){size_t t=a%b;a=b;b=t;}return a;}
static vmar_na_status interval(const void *p,size_t n,size_t width,span *s){size_t bytes;if(!mul(n,width,&bytes)||bytes>UINTPTR_MAX-(uintptr_t)p)return CAP;s->lo=(uintptr_t)p;s->hi=s->lo+bytes;return OK;}
static bool overlap(span a,span b){return a.lo<a.hi&&b.lo<b.hi&&a.lo<b.hi&&b.lo<a.hi;}
static vmar_na_status validate(view a,span *s){if(!a.p)return ARG;if(!a.m||!a.n||!a.r||!a.c)return DIM;if(a.m>1&&a.n>1){size_t g=gcd(a.r,a.c);if(a.c/g<a.m&&a.r/g<a.n)return DIM;}size_t i,j,k;span dummy;CHECK(interval(a.p,a.cap,sizeof(double),&dummy));if(!mul(a.m-1,a.r,&i)||!mul(a.n-1,a.c,&j)||!plus(i,j,&k)||k>=a.cap)return CAP;return interval(a.p,k+1,sizeof(double),s);}
static double get(view a,size_t i,size_t j){return a.p[i*a.r+j*a.c];}
static vmar_na_status na_view_is_finite(view a){for(size_t i=0;i<a.m;i++)for(size_t j=0;j<a.n;j++)if(!isfinite(get(a,i,j)))return NF;return OK;}
static view vec(vmar_na_vec a){return (view){a.data,a.length,1,a.stride,1,a.capacity};}
static view mat(vmar_na_mat a){return (view){a.data,a.rows,a.cols,a.row_stride,a.col_stride,a.capacity};}
static view vm(vmar_na_vec_mut a){return vec((vmar_na_vec){a.data,a.length,a.stride,a.capacity});}
static view mm(vmar_na_mat_mut a){return mat((vmar_na_mat){a.data,a.rows,a.cols,a.row_stride,a.col_stride,a.capacity});}
static bool same(view a,view b){return a.m==b.m&&a.n==b.n;}
vmar_na_status vmar_na_workspace_required(size_t rows,size_t cols,size_t *out){CHECK(env());if(!out)return ARG;if(!rows||!cols)return DIM;size_t n,bytes;span so;if(!mul(rows,cols,&n)||!mul(n,sizeof(double),&bytes))return CAP;CHECK(interval(out,1,sizeof(size_t),&so));*out=n;return OK;}
enum op {COPY,SCALE,ADD,SUB,AXPY,TRANS,OUTER,GEMV,GEMM,DOT,L1,L2,LINF,DIST,FROB};
static vmar_na_status scalar(enum op op,view a,view b,double *out){CHECK(env());if(!out||!a.p||((op==DOT||op==DIST)&&!b.p))return ARG;span sa,sb={0},so;CHECK(validate(a,&sa));if(op==DOT||op==DIST){CHECK(validate(b,&sb));if(!same(a,b))return DIM;}CHECK(interval(out,1,sizeof(double),&so));if(overlap(so,sa)||overlap(so,sb))return ALIAS;CHECK(na_view_is_finite(a));if(op==DOT||op==DIST)CHECK(na_view_is_finite(b));na_int acc={0};double largest=0,t;for(size_t i=0;i<a.m;i++)for(size_t j=0;j<a.n;j++){double x=get(a,i,j);switch(op){case DOT:na_product(&acc,x,get(b,i,j),1);break;case L1:na_product(&acc,fabs(x),1,1);break;case LINF:if(fabs(x)>largest)largest=fabs(x);break;case DIST:{double y=get(b,i,j);na_product(&acc,x,x,1);na_product(&acc,y,y,1);na_product(&acc,x,y,-1);na_product(&acc,x,y,-1);break;}default:na_product(&acc,x,x,1);break;}}if(op==LINF)t=largest;else if(op==L2||op==DIST||op==FROB){CHECK(na_sqrt(&acc,&t));}else{CHECK(na_round(&acc,&t));}*out=t;return OK;}
static vmar_na_status array(enum op op,double alpha,view a,view b,view o,vmar_na_workspace w){CHECK(env());bool binary=op==ADD||op==SUB||op==AXPY||op==OUTER||op==GEMV||op==GEMM;if(!a.p||!o.p||(binary&&!b.p))return ARG;span sa,sb={0},so,sw;CHECK(validate(a,&sa));if(binary)CHECK(validate(b,&sb));CHECK(validate(o,&so));if(op==TRANS){if(o.m!=a.n||o.n!=a.m)return DIM;}else if(op==OUTER){if(o.m!=a.m||o.n!=b.m)return DIM;}else if(op==GEMV||op==GEMM){if(a.n!=b.m||o.m!=a.m||o.n!=b.n)return DIM;}else if(!same(a,o)||(binary&&!same(a,b)))return DIM;if(overlap(so,sa)||overlap(so,sb))return ALIAS;size_t n;CHECK(vmar_na_workspace_required(o.m,o.n,&n));if(w.data){CHECK(interval(w.data,w.capacity,sizeof(double),&sw));if(overlap(sw,sa)||overlap(sw,sb)||overlap(sw,so))return ALIAS;}if(!w.data||w.capacity<n)return WS;CHECK(na_view_is_finite(a));if(binary)CHECK(na_view_is_finite(b));if((op==SCALE||op==AXPY)&&!isfinite(alpha))return NF;for(size_t i=0;i<o.m;i++)for(size_t j=0;j<o.n;j++){double t;na_int acc={0};if(op==COPY||op==TRANS)t=op==COPY?get(a,i,j):get(a,j,i);else{switch(op){case SCALE:na_product(&acc,alpha,get(a,i,j),1);break;case ADD:case SUB:na_product(&acc,get(a,i,j),1,1);na_product(&acc,get(b,i,j),1,op==ADD?1:-1);break;case AXPY:na_product(&acc,alpha,get(a,i,j),1);na_product(&acc,get(b,i,j),1,1);break;case OUTER:na_product(&acc,get(a,i,0),get(b,j,0),1);break;default:for(size_t k=0;k<a.n;k++)na_product(&acc,get(a,i,k),get(b,k,j),1);break;}CHECK(na_round(&acc,&t));}w.data[i*o.n+j]=t;}for(size_t i=0;i<o.m;i++)for(size_t j=0;j<o.n;j++)((double*)o.p)[i*o.r+j*o.c]=w.data[i*o.n+j];return OK;}
#define EMPTY (view){0}
vmar_na_status vmar_na_dot(vmar_na_vec x,vmar_na_vec y,double*out){return scalar(DOT,vec(x),vec(y),out);}
vmar_na_status vmar_na_distance_l2(vmar_na_vec x,vmar_na_vec y,double*out){return scalar(DIST,vec(x),vec(y),out);}
#define NORM(name,op) vmar_na_status vmar_na_##name(vmar_na_vec x,double*out){return scalar(op,vec(x),EMPTY,out);}
NORM(norm_l1,L1) NORM(norm_l2,L2) NORM(norm_linf,LINF)
vmar_na_status vmar_na_norm_frobenius(vmar_na_mat x,double*out){return scalar(FROB,mat(x),EMPTY,out);}
#define VONE(name,op) vmar_na_status vmar_na_##name(vmar_na_vec x,vmar_na_vec_mut o,vmar_na_workspace w){return array(op,1,vec(x),EMPTY,vm(o),w);}
#define VTWO(name,op) vmar_na_status vmar_na_##name(vmar_na_vec x,vmar_na_vec y,vmar_na_vec_mut o,vmar_na_workspace w){return array(op,1,vec(x),vec(y),vm(o),w);}
VONE(copy_vec,COPY) VTWO(add_vec,ADD) VTWO(sub_vec,SUB)
vmar_na_status vmar_na_scale_vec(double a,vmar_na_vec x,vmar_na_vec_mut o,vmar_na_workspace w){return array(SCALE,a,vec(x),EMPTY,vm(o),w);}
vmar_na_status vmar_na_axpy(double a,vmar_na_vec x,vmar_na_vec y,vmar_na_vec_mut o,vmar_na_workspace w){return array(AXPY,a,vec(x),vec(y),vm(o),w);}
#define MONE(name,op) vmar_na_status vmar_na_##name(vmar_na_mat x,vmar_na_mat_mut o,vmar_na_workspace w){return array(op,1,mat(x),EMPTY,mm(o),w);}
#define MTWO(name,op) vmar_na_status vmar_na_##name(vmar_na_mat x,vmar_na_mat y,vmar_na_mat_mut o,vmar_na_workspace w){return array(op,1,mat(x),mat(y),mm(o),w);}
MONE(copy_mat,COPY) MONE(transpose,TRANS) MTWO(add_mat,ADD) MTWO(sub_mat,SUB) MTWO(gemm,GEMM)
vmar_na_status vmar_na_scale_mat(double a,vmar_na_mat x,vmar_na_mat_mut o,vmar_na_workspace w){return array(SCALE,a,mat(x),EMPTY,mm(o),w);}
vmar_na_status vmar_na_outer(vmar_na_vec x,vmar_na_vec y,vmar_na_mat_mut o,vmar_na_workspace w){return array(OUTER,1,vec(x),vec(y),mm(o),w);}
vmar_na_status vmar_na_gemv(vmar_na_mat a,vmar_na_vec x,vmar_na_vec_mut o,vmar_na_workspace w){return array(GEMV,1,mat(a),vec(x),vm(o),w);}
