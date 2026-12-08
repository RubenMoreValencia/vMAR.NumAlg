#ifndef NA_SPECTRAL_SCALED_H
#define NA_SPECTRAL_SCALED_H
/* Internal mantissa/exponent arithmetic. The exponent is NOT constrained by
   the native exponent range of the mantissa. This is a stable profile, not
   an exact accumulator. A diagnostic build can force a 53-bit mantissa. */
#ifdef NA_SPECTRAL_BINARY64_MANTISSA
typedef double na_mant;
#define NA_MANT_FREXP frexp
#define NA_MANT_LDEXP ldexp
#define NA_MANT_SQRT sqrt
#define NA_MANT_FABS fabs
#define NA_MANT_COPYSIGN copysign
#define NA_MANT_DIG DBL_MANT_DIG
#else
typedef long double na_mant;
#define NA_MANT_FREXP frexpl
#define NA_MANT_LDEXP ldexpl
#define NA_MANT_SQRT sqrtl
#define NA_MANT_FABS fabsl
#define NA_MANT_COPYSIGN copysignl
#define NA_MANT_DIG LDBL_MANT_DIG
#endif
typedef struct { na_mant f; int e; } na_wide;
static inline na_wide wn(na_mant f,int e){if(f==0)return (na_wide){f,0};int q;f=NA_MANT_FREXP(f,&q);return (na_wide){f,e+q};}
static inline na_wide wd(double a){return wn((na_mant)a,0);}
static inline na_wide wneg(na_wide a){a.f=-a.f;return a;}
static inline na_wide wabs(na_wide a){a.f=NA_MANT_FABS(a.f);return a;}
static inline na_wide wa(na_wide a,na_wide b){if(!a.f)return b;if(!b.f)return a;if(a.e<b.e){na_wide t=a;a=b;b=t;}int shift=b.e-a.e;if(shift< -NA_MANT_DIG-4)return a;return wn(a.f+NA_MANT_LDEXP(b.f,shift),a.e);}
static inline na_wide ws(na_wide a,na_wide b){return wa(a,wneg(b));}
static inline na_wide wm(na_wide a,na_wide b){return wn(a.f*b.f,a.e+b.e);}
/* Callers guarantee a nonzero denominator. */
static inline na_wide wq(na_wide a,na_wide b){return wn(a.f/b.f,a.e-b.e);}
static inline na_wide wroot(na_wide a){if(!a.f)return a;if(a.e%2){a.f*=2;a.e--;}return wn(NA_MANT_SQRT(a.f),a.e/2);}
static inline na_wide whyp(na_wide a,na_wide b){return wroot(wa(wm(a,a),wm(b,b)));}
/* Compare nonnegative magnitudes, without materializing the exponent. */
static inline int wc(na_wide a,na_wide b){if(!a.f)return b.f?-1:0;if(!b.f)return 1;if(a.e!=b.e)return a.e>b.e?1:-1;return (a.f>b.f)-(a.f<b.f);}
/* Convert the leading exact integer limbs to a normalized mantissa.
   Lower limbs influence at most the last mantissa bits; not a promise of
   correctly rounded extended-precision reductions. A's binary64 rounding
   remains unchanged and is used directly for singular values and thresholds. */
static inline na_wide wiwide(const na_int *a){if(!a->n)return wd(0);size_t n=a->n;na_mant z=(na_mant)a->v[n-1];for(size_t j=1;j<n&&j<=(size_t)((NA_MANT_DIG+31)/32+1);j++)z+=NA_MANT_LDEXP((na_mant)a->v[n-1-j],-(int)(32*j));return wn(a->sign<0?-z:z,(int)(32*(n-1))-2148);}
/* Workspace transport: three binary64 pieces plus the separate exponent.
   This preserves the mantissa on the tested 53- and 64-bit profiles, and
   avoids alignment/strict-aliasing violations from casting double buffers. */
static inline void wstore(na_wide a,double *p){na_mant f=a.f;for(size_t i=0;i<3;i++){p[i]=(double)f;f-=(na_mant)p[i];}p[3]=(double)a.e;}
static inline na_wide wload(const double *p){na_mant f=(na_mant)p[2]+(na_mant)p[1];f+=(na_mant)p[0];return (na_wide){f,(int)p[3]};}
/* A final binary64 result is the only place its exponent range is imposed. */
static inline vmar_na_status wout(na_wide a,double *b){if(!isfinite(a.f))return VMAR_NA_ERR_RANGE;if(!a.f||a.e< -1074){*b=copysign(0.0,(double)a.f);return OK;}na_mant f=NA_MANT_FABS(a.f);if(a.e>1024)return VMAR_NA_ERR_RANGE;if(a.e==1024){if(f>=(na_mant)(1.0L-0x1p-54L))return VMAR_NA_ERR_RANGE;if(f>(na_mant)(1.0L-0x1p-53L)){*b=copysign(DBL_MAX,(double)a.f);return OK;}}double z=(double)NA_MANT_LDEXP(a.f,a.e);if(!isfinite(z))return VMAR_NA_ERR_RANGE;*b=z;return OK;}
#endif
