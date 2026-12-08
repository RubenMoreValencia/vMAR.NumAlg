#include <vmar_numalg/numalg.h>
#include <stdio.h>
#define V(a,n) ((vmar_na_vec){a,n,1,n})
#define VO(a,n) ((vmar_na_vec_mut){a,n,1,n})
#define M(a,m,n) ((vmar_na_mat){a,m,n,n,1,(m)*(n)})
#define MO(a,m,n) ((vmar_na_mat_mut){a,m,n,n,1,(m)*(n)})
#define W(a,n) ((vmar_na_workspace){a,n})
#define GO(e) do { if((e)!=VMAR_NA_OK)return 1; }while(0)
static void row(const char*id,const double*x,size_t n){for(size_t i=0;i<n;i++)printf("%s,%zu,%.17g\n",id,i,x[i]);}
int main(void){double a[]={3,4},b[]={-3,4},z[]={0,0},v[]={1,2,3},q[]={4,-5,6},k[]={1,2},j[]={3,4,5},A[]={1,2,3,4,5,6},B[]={1,2,0,1,-1,0},t[]={1,0,-1},F[]={1,2,2,4},o[6],w[6];
 puts("id,index,value");GO(vmar_na_norm_l2(V(a,2),o));row("R01",o,1);GO(vmar_na_norm_l1(V(b,2),o));row("R02",o,1);GO(vmar_na_norm_linf(V(b,2),o));row("R03",o,1);GO(vmar_na_dot(V(v,3),V(q,3),o));row("R04",o,1);GO(vmar_na_distance_l2(V(a,2),V(z,2),o));row("R05",o,1);GO(vmar_na_outer(V(k,2),V(j,3),MO(o,2,3),W(w,6)));row("R06",o,6);GO(vmar_na_gemv(M(A,2,3),V(t,3),VO(o,2),W(w,2)));row("R07",o,2);GO(vmar_na_gemm(M(A,2,3),M(B,3,2),MO(o,2,2),W(w,4)));row("R08",o,4);GO(vmar_na_transpose(M(A,2,3),MO(o,3,2),W(w,6)));row("R09",o,6);GO(vmar_na_norm_frobenius(M(F,2,2),o));row("R10",o,1);return 0;}
