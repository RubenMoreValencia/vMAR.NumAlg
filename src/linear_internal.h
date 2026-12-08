#ifndef NA_LINEAR_INTERNAL_H
#define NA_LINEAR_INTERNAL_H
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
static inline vmar_na_status env(void){if(sizeof(double)!=8||FLT_RADIX!=2||DBL_MANT_DIG!=53||DBL_MAX_EXP!=1024||DBL_MIN_EXP!=-1021||fegetround()!=FE_TONEAREST)return ENV;double one=1;uint64_t b;memcpy(&b,&one,8);if(b!=UINT64_C(0x3ff0000000000000))return ENV;volatile double tiny=DBL_TRUE_MIN,two=2,normal=DBL_MIN;volatile double p=tiny*two,q=normal/two;uint64_t pb,qb;double pp=p,qq=q;memcpy(&pb,&pp,8);memcpy(&qb,&qq,8);return pb==2&&qb==UINT64_C(0x8000000000000)?OK:ENV;}
static inline bool mul(size_t a,size_t b,size_t *c){if(b&&a>SIZE_MAX/b)return false;*c=a*b;return true;}
static inline bool plus(size_t a,size_t b,size_t *c){if(a>SIZE_MAX-b)return false;*c=a+b;return true;}
static inline size_t gcd(size_t a,size_t b){while(b){size_t t=a%b;a=b;b=t;}return a;}
static inline vmar_na_status interval(const void *p,size_t n,size_t width,span *s){size_t bytes;if(!mul(n,width,&bytes)||bytes>UINTPTR_MAX-(uintptr_t)p)return CAP;s->lo=(uintptr_t)p;s->hi=s->lo+bytes;return OK;}
static inline bool overlap(span a,span b){return a.lo<a.hi&&b.lo<b.hi&&a.lo<b.hi&&b.lo<a.hi;}
static inline vmar_na_status validate(view a,span *s){if(!a.p)return ARG;if(!a.m||!a.n||!a.r||!a.c)return DIM;if(a.m>1&&a.n>1){size_t g=gcd(a.r,a.c);if(a.c/g<a.m&&a.r/g<a.n)return DIM;}size_t i,j,k;span dummy;CHECK(interval(a.p,a.cap,sizeof(double),&dummy));if(!mul(a.m-1,a.r,&i)||!mul(a.n-1,a.c,&j)||!plus(i,j,&k)||k>=a.cap)return CAP;return interval(a.p,k+1,sizeof(double),s);}
static inline double get(view a,size_t i,size_t j){return a.p[i*a.r+j*a.c];}
static inline vmar_na_status na_view_is_finite(view a){for(size_t i=0;i<a.m;i++)for(size_t j=0;j<a.n;j++)if(!isfinite(get(a,i,j)))return NF;return OK;}
static inline view vec(vmar_na_vec a){return (view){a.data,a.length,1,a.stride,1,a.capacity};}
static inline view mat(vmar_na_mat a){return (view){a.data,a.rows,a.cols,a.row_stride,a.col_stride,a.capacity};}
static inline view vm(vmar_na_vec_mut a){return vec((vmar_na_vec){a.data,a.length,a.stride,a.capacity});}
static inline view mm(vmar_na_mat_mut a){return mat((vmar_na_mat){a.data,a.rows,a.cols,a.row_stride,a.col_stride,a.capacity});}
static inline bool same(view a,view b){return a.m==b.m&&a.n==b.n;}

#endif
