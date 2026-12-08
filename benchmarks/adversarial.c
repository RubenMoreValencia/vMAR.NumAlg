#include <vmar_numalg/numalg.h>
#include <math.h>
#include <stdio.h>
#include <float.h>
#define V(a,n) ((vmar_na_vec){a,n,1,n})
static void dotcase(const char*id,const double*x,const double*y,size_t n){double s=0,c=0,o=77;for(size_t i=0;i<n;i++){double p=x[i]*y[i],t=s+p;c+=fabs(s)>=fabs(p)?(s-t)+p:(p-t)+s;s=t;}vmar_na_status st=vmar_na_dot(V(x,n),V(y,n),&o);printf("%s,%.17g,%.17g,%d,%.17g\n",id,s,s+c,(int)st,o);}
static void normcase(const char*id,const double*x,size_t n){double s=0,h=0,o=77;for(size_t i=0;i<n;i++){s+=x[i]*x[i];h=hypot(h,x[i]);}vmar_na_status st=vmar_na_norm_l2(V(x,n),&o);printf("%s,%.17g,%.17g,%d,%.17g\n",id,sqrt(s),h,(int)st,o);}
int main(void){puts("id,direct,stable,exact_status,exact_value");dotcase("cancel",(double[]){1e16,1,-1e16},(double[]){1,1,1},3);dotcase("products_overflow",(double[]){0x1p600,-0x1p600,1},(double[]){0x1p600,0x1p600,1},3);dotcase("products_underflow",(double[]){DBL_TRUE_MIN,DBL_TRUE_MIN},(double[]){.5,.5},2);normcase("norm_large",(double[]){1e200,1e200},2);normcase("norm_small",(double[]){1e-200,1e-200},2);normcase("norm_overflow",(double[]){DBL_MAX,DBL_MAX},2);return 0;}
