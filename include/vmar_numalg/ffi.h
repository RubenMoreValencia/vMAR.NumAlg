#ifndef VMAR_NUMALG_FFI_H
#define VMAR_NUMALG_FFI_H
#include <stdint.h>
/* FFI candidate protocol 1.0.0. Arrays have fixed length request[5], sizes[7],
 * status[1], abi[1]. Caller owns valid, aligned, disjoint metadata/output.
 * request = op,m,n,p,space. sizes = lengths of a,b,c,d,e,params,out in doubles.
 * All matrices row-major; all permutations zero-based. See docs/FFI_V1.md. */
#define VMAR_NA_FFI_ABI_V1 INT32_C(10000)
#define VMAR_NA_FFI_ERR_ALLOC INT32_C(15)
#define VMAR_NA_FFI_ERR_LIMIT INT32_C(16)
void vmar_na_ffi_abi_v1(int32_t *abi);
void vmar_na_ffi_layout_v1(const int32_t *request,int32_t *sizes,int32_t *status);
void vmar_na_ffi_run_v1(const int32_t *request,const int32_t *sizes,
 const double *a,const double *b,const double *c,const double *d,const double *e,
 const double *params,double *out,int32_t *status);
#endif
