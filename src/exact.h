#ifndef NA_EXACT_H
#define NA_EXACT_H
#include <stdint.h>
#include <stddef.h>
#include <limits.h>
#include <stdbool.h>
#include <vmar_numalg/status.h>
#define NA_LIMBS ((4200 + sizeof(size_t)*CHAR_BIT + 31)/32)
typedef struct { uint32_t v[NA_LIMBS]; size_t n; int sign; } na_int;
__attribute__((visibility("hidden"))) void na_product(na_int *a,double x,double y,int sign);
__attribute__((visibility("hidden"))) vmar_na_status na_round(const na_int *a,double *out);
__attribute__((visibility("hidden"))) vmar_na_status na_sqrt(const na_int *a,double *out);
#endif
