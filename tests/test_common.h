#include <vmar_numalg/numalg.h>
#include <stdio.h>
#include <math.h>
#include <float.h>
#include <string.h>
#include <stdint.h>
#include <fenv.h>
#define V(p,n) ((vmar_na_vec){p,n,1,n})
#define VO(p,n) ((vmar_na_vec_mut){p,n,1,n})
#define M(p,m,n) ((vmar_na_mat){p,m,n,n,1,(m)*(n)})
#define MO(p,m,n) ((vmar_na_mat_mut){p,m,n,n,1,(m)*(n)})
#define W(p,n) ((vmar_na_workspace){p,n})
static int total,passed;
#define TEST(id,expr) do{total++;if(expr){passed++;printf("%s PASS\n",id);}else{printf("%s FAIL\n",id);}}while(0)
static inline int bits_equal(double a,double b){return memcmp(&a,&b,8)==0;}
static inline int equal_array(const double*a,const double*b,size_t n){return memcmp(a,b,n*sizeof(double))==0;}
static inline int all77(const double*a,size_t n){for(size_t i=0;i<n;i++)if(a[i]!=77)return 0;return 1;}
static inline int finish(void){printf("%d/%d PASS\n",passed,total);return passed!=total;}
