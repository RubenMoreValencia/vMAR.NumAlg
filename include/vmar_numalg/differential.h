#ifndef VMAR_NUMALG_DIFFERENTIAL_H
#define VMAR_NUMALG_DIFFERENTIAL_H
#include "workspace.h"
/* Additive NA-AD-01. All arrays packed row-major; component planes contiguous.
 * request[6]={op,m,n,p,context,k}; sizes[5]={a,b,out,workspace doubles,indices}.
 * See docs/DIFERENCIAL_1_2.md. Native caller owns all buffers. */
enum { VMAR_AD_ADD=1, VMAR_AD_SUB=2, VMAR_AD_CONJ=3, VMAR_AD_GEMM=4,
       VMAR_AD_DIV=5, VMAR_AD_SOLVE=6, VMAR_AD_UNARY=7, VMAR_AD_BINARY=8,
       VMAR_AD_QR=9, VMAR_AD_GEMM_BLOCK=10 };
enum { VMAR_AD_EXP=1, VMAR_AD_LOG=2, VMAR_AD_SQRT=3, VMAR_AD_POW_INT=4,
       VMAR_AD_SIN=5, VMAR_AD_COS=6, VMAR_AD_TAN=7, VMAR_AD_TANH=8,
       VMAR_AD_SIGMOID=9, VMAR_AD_NEG=10 };
enum { VMAR_AD_BADD=1, VMAR_AD_BSUB=2, VMAR_AD_BMUL=3, VMAR_AD_BDIV=4, VMAR_AD_ATAN2=5 };
vmar_na_status vmar_na_ad_layout(const int32_t request[6],size_t sizes[5]);
vmar_na_status vmar_na_ad_run(const int32_t request[6],const double *a,size_t ac,
 const double *b,size_t bc,double *out,size_t oc,vmar_na_work w);
/* Separate extension protocol; v1 remains unchanged. resources[3] gives
 * native workspace doubles, indices and total accounted FFI bytes. */
void vmar_na_ad_ffi_abi(int32_t *abi);
void vmar_na_ad_ffi_layout(const int32_t request[6],int32_t sizes[3],double resources[3],int32_t *status);
void vmar_na_ad_ffi_run(const int32_t request[6],const int32_t sizes[3],const double *a,const double *b,double *out,int32_t *status);
#endif
