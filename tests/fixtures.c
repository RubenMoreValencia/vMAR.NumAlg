#include "test_common.h"
int main(void){
{
double a[]={0x1.8000000000000p+1,0x1.0000000000000p+2};
double o=77;
TEST("N01",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4000000000000p+2)));
}
{
double a[]={0x1.0000000000000p+600,0x0.0p+0};
double o=77;
TEST("N02",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+600)));
}
{
double a[]={0x1.0000000000000p-600,0x0.0p+0};
double o=77;
TEST("N03",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p-600)));
}
{
double a[]={0x1.4e718d7d7625ap+664,0x1.4e718d7d7625ap+664};
double o=77;
TEST("N04",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d8f9811335b57p+664)));
}
{
double a[]={0x1.87e92154ef7acp-665,0x1.87e92154ef7acp-665};
double o=77;
TEST("N05",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.151f68876f410p-664)));
}
{
double a[]={0x0.0000000000001p-1022,0x0.0000000000001p-1022};
double o=77;
TEST("N06",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0000000000001p-1022)));
}
{
double a[]={0x1.fffffffffffffp+1023,0x1.fffffffffffffp+1023};
double o=77;
TEST("N07",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x0.0p+0,0x0.0p+0};
double o=77;
TEST("N08",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.8000000000000p+1,0x1.0000000000000p+2};
double o=77;
TEST("N09",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c000000000000p+2)));
}
{
double a[]={0x1.fffffffffffffp+1023,0x1.fffffffffffffp+1023};
double o=77;
TEST("N10",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.8000000000000p+1,0x1.0000000000000p+2};
double o=77;
TEST("N11",vmar_na_norm_linf(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+2)));
}
{
double a[]={NAN,0x1.0000000000000p+0};
double o=77;
TEST("N12",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_ERR_NONFINITE && (o==77));
}
{
double a[]={INFINITY};
double o=77;
TEST("N13",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_ERR_NONFINITE && (o==77));
}
{
double a[]={0x1.0000000000000p+0,0x1.0000000000000p-53};
double o=77;
TEST("N14",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.0000000000000p+0,0x1.8000000000000p-52};
double o=77;
TEST("N15",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000002p+0)));
}
{
double a[]={0x1.1c37937e08000p+53,0x1.0000000000000p+0,-0x1.1c37937e08000p+53};
double b[]={0x1.0000000000000p+0,0x1.0000000000000p+0,0x1.0000000000000p+0};
double o=77;
TEST("D01",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.0000000000000p+600,0x1.0000000000000p+600,0x1.0000000000000p+0};
double b[]={0x1.0000000000000p+600,-0x1.0000000000000p+600,0x1.0000000000000p+0};
double o=77;
TEST("D02",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.0000000000000p+600,0x1.0000000000000p-600};
double b[]={0x1.0000000000000p-600,0x1.0000000000000p+600};
double o=77;
TEST("D03",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+1)));
}
{
double a[]={0x0.0000000000001p-1022};
double b[]={0x1.0000000000000p-1};
double o=77;
TEST("D04",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x0.0000000000001p-1022};
double b[]={0x1.0000000000000p-1};
double o=77;
TEST("D05",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,-0x0.0p+0)));
}
{
double a[]={0x0.0000000000001p-1022,0x0.0000000000001p-1022};
double b[]={0x1.0000000000000p-1,0x1.0000000000000p-1};
double o=77;
TEST("D06",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0000000000001p-1022)));
}
{
double a[]={0x1.fffffffffffffp+1023};
double b[]={0x1.0000000000000p+1};
double o=77;
TEST("D07",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={INFINITY};
double b[]={0x0.0p+0};
double o=77;
TEST("D08",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_ERR_NONFINITE && (o==77));
}
{
double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.8000000000000p+1};
double b[]={0x1.0000000000000p+2,-0x1.4000000000000p+2,0x1.8000000000000p+2};
double o=77;
TEST("D09",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.8000000000000p+3)));
}
{
double a[]={0x1.fffffffffffffp+1023,0x1.fffffffffffffp+1023};
double b[]={0x1.0000000000000p+0,-0x1.0000000000000p+0};
double o=77;
TEST("D10",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.8000000000000p+1,0x1.0000000000000p+2};
double b[]={0x0.0p+0,0x0.0p+0};
double o=77;
TEST("S01",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4000000000000p+2)));
}
{
double a[]={0x1.fffffffffffffp+1023};
double b[]={-0x1.fffffffffffffp+1023};
double o=77;
TEST("S02",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x0.0000000000001p-1022};
double b[]={0x0.0p+0};
double o=77;
TEST("S03",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0000000000001p-1022)));
}
{
double a[]={0x1.0000000000000p+600};
double b[]={0x1.0000000000000p+600};
double o=77;
TEST("S04",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.4e718d7d7625ap+664,0x1.4e718d7d7625ap+664};
double b[]={0x0.0p+0,0x0.0p+0};
double o=77;
TEST("S05",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d8f9811335b57p+664)));
}
{
double a[]={0x1.87e92154ef7acp-665,0x1.87e92154ef7acp-665};
double b[]={0x0.0p+0,0x0.0p+0};
double o=77;
TEST("S06",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.151f68876f410p-664)));
}
{
double a[]={-0x0.0p+0,0x1.0000000000000p+0,0x0.0000000000001p-1022};
double o[3],w[3]; for(size_t i=0;i<3;i++)o[i]=77;
double e[]={-0x0.0p+0,0x1.0000000000000p+0,0x0.0000000000001p-1022};
TEST("V01",vmar_na_copy_vec(V(a,3),VO(o,3),W(w,3))==VMAR_NA_OK && (equal_array(o,e,3)));
}
{
double a[]={0x1.0000000000000p+1,-0x1.8000000000000p+1};
double o[2],w[2]; for(size_t i=0;i<2;i++)o[i]=77;
double e[]={0x1.0000000000000p+2,-0x1.8000000000000p+2};
TEST("V02",vmar_na_scale_vec(0x1.0000000000000p+1,V(a,2),VO(o,2),W(w,2))==VMAR_NA_OK && (equal_array(o,e,2)));
}
{
double a[]={0x1.fffffffffffffp+1023};
double o[1],w[1]; for(size_t i=0;i<1;i++)o[i]=77;
TEST("V03",vmar_na_scale_vec(0x1.0000000000000p+1,V(a,1),VO(o,1),W(w,1))==VMAR_NA_ERR_RANGE && (all77(o,1)));
}
{
double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1};
double b[]={0x1.8000000000000p+1,0x1.0000000000000p+2};
double o[2],w[2]; for(size_t i=0;i<2;i++)o[i]=77;
double e[]={0x1.0000000000000p+2,0x1.8000000000000p+2};
TEST("V04",vmar_na_add_vec(V(a,2),V(b,2),VO(o,2),W(w,2))==VMAR_NA_OK && (equal_array(o,e,2)));
}
{
double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1};
double b[]={0x1.8000000000000p+1,0x1.0000000000000p+2};
double o[2],w[2]; for(size_t i=0;i<2;i++)o[i]=77;
double e[]={-0x1.0000000000000p+1,-0x1.0000000000000p+1};
TEST("V05",vmar_na_sub_vec(V(a,2),V(b,2),VO(o,2),W(w,2))==VMAR_NA_OK && (equal_array(o,e,2)));
}
{
double a[]={0x1.fffffffffffffp+1023};
double b[]={-0x1.fffffffffffffp+1023};
double o[1],w[1]; for(size_t i=0;i<1;i++)o[i]=77;
double e[]={0x1.fffffffffffffp+1023};
TEST("V06",vmar_na_axpy(0x1.0000000000000p+1,V(a,1),V(b,1),VO(o,1),W(w,1))==VMAR_NA_OK && (equal_array(o,e,1)));
}
{
double a[]={NAN};
double b[]={0x1.0000000000000p+0};
double o[1],w[1]; for(size_t i=0;i<1;i++)o[i]=77;
TEST("V07",vmar_na_axpy(0x0.0p+0,V(a,1),V(b,1),VO(o,1),W(w,1))==VMAR_NA_ERR_NONFINITE && (all77(o,1)));
}
{
double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1};
double b[]={0x1.8000000000000p+1,0x1.0000000000000p+2,0x1.4000000000000p+2};
double o[6],w[6]; for(size_t i=0;i<6;i++)o[i]=77;
double e[]={0x1.8000000000000p+1,0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2,0x1.0000000000000p+3,0x1.4000000000000p+3};
TEST("V08",vmar_na_outer(V(a,2),V(b,3),MO(o,2,3),W(w,6))==VMAR_NA_OK && (equal_array(o,e,6)));
}
{
double a[]={0x1.fffffffffffffp+1023};
double b[]={0x1.0000000000000p+1};
double o[1],w[1]; for(size_t i=0;i<1;i++)o[i]=77;
TEST("V09",vmar_na_outer(V(a,1),V(b,1),MO(o,1,1),W(w,1))==VMAR_NA_ERR_RANGE && (all77(o,1)));
}
{
double a[]={0x1.0000000000000p+0,0x1.fffffffffffffp+1023};
double b[]={0x1.0000000000000p+0,0x1.fffffffffffffp+1023};
double o[2],w[2]; for(size_t i=0;i<2;i++)o[i]=77;
TEST("V10",vmar_na_add_vec(V(a,2),V(b,2),VO(o,2),W(w,2))==VMAR_NA_ERR_RANGE && (all77(o,2)));
}
{
double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.8000000000000p+1,0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2};
double b[]={0x1.0000000000000p+0,0x0.0p+0,-0x1.0000000000000p+0};
double o[2],w[2]; for(size_t i=0;i<2;i++)o[i]=77;
double e[]={-0x1.0000000000000p+1,-0x1.0000000000000p+1};
TEST("M01",vmar_na_gemv(M(a,2,3),V(b,3),VO(o,2),W(w,2))==VMAR_NA_OK && (equal_array(o,e,2)));
}
{
double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.8000000000000p+1,0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2};
double b[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x0.0p+0,0x1.0000000000000p+0,-0x1.0000000000000p+0,0x0.0p+0};
double o[4],w[4]; for(size_t i=0;i<4;i++)o[i]=77;
double e[]={-0x1.0000000000000p+1,0x1.0000000000000p+2,-0x1.0000000000000p+1,0x1.a000000000000p+3};
TEST("M02",vmar_na_gemm(M(a,2,3),M(b,3,2),MO(o,2,2),W(w,4))==VMAR_NA_OK && (equal_array(o,e,4)));
}
{
double a[]={0x1.0000000000000p+600,0x1.0000000000000p+600,0x1.0000000000000p+0};
double b[]={0x1.0000000000000p+600,-0x1.0000000000000p+600,0x1.0000000000000p+0};
double o[1],w[1]; for(size_t i=0;i<1;i++)o[i]=77;
double e[]={0x1.0000000000000p+0};
TEST("M03",vmar_na_gemm(M(a,1,3),M(b,3,1),MO(o,1,1),W(w,1))==VMAR_NA_OK && (equal_array(o,e,1)));
}
{
double a[]={0x1.0000000000000p+0,-0x0.0p+0,0x1.8000000000000p+1,0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2};
double o[6],w[6]; for(size_t i=0;i<6;i++)o[i]=77;
double e[]={0x1.0000000000000p+0,0x1.0000000000000p+2,-0x0.0p+0,0x1.4000000000000p+2,0x1.8000000000000p+1,0x1.8000000000000p+2};
TEST("M04",vmar_na_transpose(M(a,2,3),MO(o,3,2),W(w,6))==VMAR_NA_OK && (equal_array(o,e,6)));
}
{
double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.0000000000000p+1,0x1.0000000000000p+2};
double o=77;
TEST("M05",vmar_na_norm_frobenius(M(a,2,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4000000000000p+2)));
}
{
double a[]={0x1.0000000000000p+0,0x1.0000000000000p+0,0x1.fffffffffffffp+1023,0x1.fffffffffffffp+1023};
double b[]={0x1.0000000000000p+0,0x1.0000000000000p+0};
double o[2],w[2]; for(size_t i=0;i<2;i++)o[i]=77;
TEST("M06",vmar_na_gemv(M(a,2,2),V(b,2),VO(o,2),W(w,2))==VMAR_NA_ERR_RANGE && (all77(o,2)));
}
{
double a[]={0x1.0000000000000p+0,0x0.0p+0};
double b[]={0x0.0p+0,NAN};
double o[1],w[1]; for(size_t i=0;i<1;i++)o[i]=77;
TEST("M07",vmar_na_gemm(M(a,1,2),M(b,2,1),MO(o,1,1),W(w,1))==VMAR_NA_ERR_NONFINITE && (all77(o,1)));
}
{
double a[]={-0x0.0p+0,0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.8000000000000p+1};
double o[4],w[4]; for(size_t i=0;i<4;i++)o[i]=77;
double e[]={-0x0.0p+0,0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.8000000000000p+1};
TEST("M08",vmar_na_copy_mat(M(a,2,2),MO(o,2,2),W(w,4))==VMAR_NA_OK && (equal_array(o,e,4)));
}
{
double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.8000000000000p+1,0x1.0000000000000p+2};
double o[4],w[4]; for(size_t i=0;i<4;i++)o[i]=77;
double e[]={-0x1.0000000000000p+1,-0x1.0000000000000p+2,-0x1.8000000000000p+2,-0x1.0000000000000p+3};
TEST("M09",vmar_na_scale_mat(-0x1.0000000000000p+1,M(a,2,2),MO(o,2,2),W(w,4))==VMAR_NA_OK && (equal_array(o,e,4)));
}
{
double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1};
double b[]={0x1.8000000000000p+1,0x1.0000000000000p+2};
double o[2],w[2]; for(size_t i=0;i<2;i++)o[i]=77;
double e[]={0x1.0000000000000p+2,0x1.8000000000000p+2};
TEST("M10",vmar_na_add_mat(M(a,1,2),M(b,1,2),MO(o,1,2),W(w,2))==VMAR_NA_OK && (equal_array(o,e,2)));
}
{
double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1};
double b[]={0x1.8000000000000p+1,0x1.0000000000000p+2};
double o[2],w[2]; for(size_t i=0;i<2;i++)o[i]=77;
double e[]={-0x1.0000000000000p+1,-0x1.0000000000000p+1};
TEST("M11",vmar_na_sub_mat(M(a,1,2),M(b,1,2),MO(o,1,2),W(w,2))==VMAR_NA_OK && (equal_array(o,e,2)));
}
return finish();
}
