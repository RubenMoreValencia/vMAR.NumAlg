#include "test_common.h"
#if defined(__SSE2__)
#include <xmmintrin.h>
#endif
#define T(id,expr) TEST("CT-A" #id,expr)
#define S VMAR_NA_OK
#define D VMAR_NA_ERR_DIMENSION
#define C VMAR_NA_ERR_CAPACITY
#define A VMAR_NA_ERR_ALIAS
int main(void){double x[]={1,2,3,4,5,6},y[]={1,2,3,4,5,6},o[8],w[8],s=77;size_t n=77;for(int i=0;i<8;i++)o[i]=77;
T(01,vmar_na_norm_l1(V(x,0),&s)==D&&s==77);
T(02,vmar_na_norm_l1((vmar_na_vec){x,2,0,6},&s)==D&&s==77);
T(03,vmar_na_copy_mat(M(x,2,3),MO(o,2,3),W(w,6))==S&&equal_array(x,o,6));
T(04,vmar_na_copy_mat((vmar_na_mat){x,2,3,1,2,6},MO(o,2,3),W(w,6))==S&&equal_array(o,(double[]){1,3,5,2,4,6},6));
{double p[]={1,NAN,2,NAN,3},q[]={77,NAN,77,NAN,77};T(05,vmar_na_copy_mat((vmar_na_mat){p,1,3,1,2,5},(vmar_na_mat_mut){q,1,3,1,2,5},W(w,3))==S&&q[0]==1&&q[2]==2&&q[4]==3&&isnan(q[1])&&isnan(q[3]));}
T(06,vmar_na_copy_mat((vmar_na_mat){x,3,2,1,3,6},MO(o,3,2),W(w,6))==S&&equal_array(o,(double[]){1,4,2,5,3,6},6));
T(07,vmar_na_norm_frobenius((vmar_na_mat){x,3,2,2,4,6},&s)==D&&s==77);
T(08,vmar_na_norm_l1((vmar_na_vec){x,3,SIZE_MAX,6},&s)==C&&s==77);
T(09,vmar_na_norm_frobenius((vmar_na_mat){x,2,2,SIZE_MAX,2,6},&s)==C&&s==77);
T(10,vmar_na_norm_l1((vmar_na_vec){x,3,2,4},&s)==C&&s==77);
T(11,vmar_na_norm_l1((vmar_na_vec){x,1,1,SIZE_MAX},&s)==C&&s==77);
T(12,vmar_na_norm_l1(V(NULL,1),&s)==VMAR_NA_ERR_ARGUMENT&&s==77);
T(13,vmar_na_dot(V(x,2),V(y,3),&s)==D&&s==77);
T(14,vmar_na_gemm(M(x,2,3),M(y,2,3),MO(o,2,3),W(w,6))==D);
T(15,vmar_na_copy_vec(V(x,3),VO(x,3),W(w,3))==A&&x[0]==1);
T(16,vmar_na_copy_vec(V(x,3),VO(x+1,3),W(w,3))==A&&x[1]==2);
T(17,vmar_na_dot(V(x,3),V(x,3),&s)==S&&s==14);
T(18,vmar_na_copy_vec(V(x,3),VO(o,3),W(o,3))==A);
T(19,vmar_na_copy_vec(V(x,3),VO(o,3),W(w,2))==VMAR_NA_ERR_WORKSPACE);
T(20,vmar_na_workspace_required(SIZE_MAX,2,&n)==C&&n==77);
for(int i=0;i<8;i++)o[i]=77;
T(21,vmar_na_scale_vec(0,V(((double[]){1,NAN}),2),VO(o,2),W(w,2))==VMAR_NA_ERR_NONFINITE&&all77(o,8));
T(22,vmar_na_gemv(M(((double[]){1,0,DBL_MAX,DBL_MAX}),2,2),V(((double[]){1,1}),2),VO(o,2),W(w,2))==VMAR_NA_ERR_RANGE&&all77(o,8));
T(23,vmar_na_add_vec(V(((double[]){1,DBL_MAX}),2),V(((double[]){1,DBL_MAX}),2),VO(o,2),W(w,2))==VMAR_NA_ERR_RANGE&&all77(o,8));
if(fesetround(FE_UPWARD))return 2;
s=77;T(24,vmar_na_norm_l1(V(x,2),&s)==VMAR_NA_ERR_ENV&&s==77);if(fesetround(FE_TONEAREST))return 2;
#if defined(__SSE2__)
unsigned old=_mm_getcsr();_mm_setcsr(old|0x8040u);T(25,vmar_na_norm_l1(V(x,2),&s)==VMAR_NA_ERR_ENV&&s==77);_mm_setcsr(old);
#else
puts("CT-A25 SKIP: SSE FTZ/DAZ control unavailable; runtime probe remains active");
#endif
T(26,vmar_na_dot(V(x,2),V(y,2),x)==A&&x[0]==1);
T(27,vmar_na_workspace_required(2,3,&n)==S&&n==6&&vmar_na_copy_mat(M(x,2,3),MO(o,2,3),W(w,n))==S);
T(28,vmar_na_norm_frobenius((vmar_na_mat){x,1,1,SIZE_MAX,SIZE_MAX,1},&s)==S&&s==1);
T(29,vmar_na_copy_vec((vmar_na_vec){x,2,2,5},(vmar_na_vec_mut){x+1,2,2,5},W(w,2))==A);
T(30,vmar_na_copy_vec(V(((double[]){-0.0}),1),VO(o,1),W(w,1))==S&&bits_equal(o[0],-0.0));
return finish();}
