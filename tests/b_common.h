#include "test_common.h"
#include <stdlib.h>
#define OK VMAR_NA_OK
#define ZP VMAR_NA_ERR_ZERO_PIVOT
#define P(p,n) ((vmar_na_perm){p,n,n})
#define PO(p,n) ((vmar_na_perm_mut){p,n,n})
#define RP ((vmar_na_rank_policy){0,1e-12})
/* Tests use bounded dimensions <= 10; full contractual workspace allocated. */
static double scratch[4096];
static size_t indices[256];
#define BW ((vmar_na_work){W(scratch,4096),indices,256})
static inline int near(double a,double b,double tol){return isfinite(a)&&fabs(a-b)<=tol;}
static inline int nearv(const double *a,const double *b,size_t n,double tol){for(size_t i=0;i<n;i++)if(!near(a[i],b[i],tol))return 0;return 1;}
static inline void fill77(double*a,size_t n){for(size_t i=0;i<n;i++)a[i]=77;}
static inline double infnorm(const double*a,size_t m,size_t n){double mx=0;for(size_t i=0;i<m;i++){double s=0;for(size_t j=0;j<n;j++)s+=fabs(a[i*n+j]);mx=fmax(mx,s);}return mx;}
static inline void multiply(const double*a,const double*b,double*c,size_t m,size_t n,size_t p){for(size_t i=0;i<m;i++)for(size_t j=0;j<p;j++){c[i*p+j]=0;for(size_t k=0;k<n;k++)c[i*p+j]+=a[i*n+k]*b[k*p+j];}}
static inline double luerr(const double*a,const double*f,const size_t*p,size_t n){double d[100];for(size_t i=0;i<n;i++)for(size_t j=0;j<n;j++){double s=0;for(size_t k=0;k<n;k++){double l=i==k?1:i>k?f[i*n+k]:0;double u=k<=j?f[k*n+j]:0;s+=l*u;}d[i*n+j]=a[p[i]*n+j]-s;}return infnorm(d,n,n)/infnorm(a,n,n);}
static inline double qrerr(const double*a,const double*f,const double*q,const size_t*p,size_t m,size_t n){size_t k=m<n?m:n;double d[100];for(size_t i=0;i<m;i++)for(size_t j=0;j<n;j++){double s=0;for(size_t l=0;l<k&&l<=j;l++)s+=q[i*k+l]*f[l*n+j];d[i*n+j]=a[i*n+p[j]]-s;}return infnorm(d,m,n)/infnorm(a,m,n);}
static inline double orth(const double*q,size_t m,size_t k){double d[100];for(size_t i=0;i<k;i++)for(size_t j=0;j<k;j++){double s=0;for(size_t l=0;l<m;l++)s+=q[l*k+i]*q[l*k+j];d[i*k+j]=s-(i==j);}return infnorm(d,k,k);}
static inline double cholerr(const double*a,const double*l,size_t n){double d[100];for(size_t i=0;i<n;i++)for(size_t j=0;j<n;j++){double s=0;for(size_t k=0;k<n;k++)s+=l[i*n+k]*l[j*n+k];d[i*n+j]=s-a[i*n+j];}return infnorm(d,n,n)/infnorm(a,n,n);}
