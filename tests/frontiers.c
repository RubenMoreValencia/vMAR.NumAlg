#include "test_common.h"
#include "../src/exact.h"
int main(void){
size_t checks=0;double a[64]={0},b[64],w[64],out=77;for(size_t m=1;m<=4;m++)for(size_t n=1;n<=4;n++)for(size_t r=1;r<=10;r++)for(size_t c=1;c<=10;c++){bool seen[64]={0},collision=false;for(size_t i=0;i<m;i++)for(size_t j=0;j<n;j++){size_t q=i*r+j*c;if(seen[q])collision=true;seen[q]=true;}vmar_na_status s=vmar_na_copy_mat((vmar_na_mat){a,m,n,r,c,64},MO(b,m,n),W(w,m*n));if(s!=(collision?VMAR_NA_ERR_DIMENSION:VMAR_NA_OK))return 1;checks++;}TEST("FF01",checks==1600);
/* Internal exact residual, not a public B implementation. */
na_int z={0};na_product(&z,1e16,1,1);na_product(&z,1e16,1,-1);na_product(&z,1,1,-1);TEST("FF02 internal residual",na_round(&z,&out)==VMAR_NA_OK&&out==-1);
z=(na_int){0};na_product(&z,DBL_TRUE_MIN,0.5,-1);TEST("FF03 partial: signed underflow only; eta reserved B",na_round(&z,&out)==VMAR_NA_OK&&bits_equal(out,-0.0));
z=(na_int){0};na_product(&z,1,1,1);na_product(&z,0x1p-52,1,1);na_product(&z,0x1p-53,0x1p-53,1);TEST("FF06 root midpoint even",na_sqrt(&z,&out)==VMAR_NA_OK&&bits_equal(out,1));
TEST("FF07 limb bound",NA_LIMBS==(4200+sizeof(size_t)*CHAR_BIT+31)/32);
size_t n=77;TEST("FF11",vmar_na_workspace_required(2,3,&n)==VMAR_NA_OK&&n==6);
n=77;TEST("FF14",vmar_na_workspace_required(SIZE_MAX/sizeof(double)+1,1,&n)==VMAR_NA_ERR_CAPACITY&&n==77);
TEST("A-edge-max",vmar_na_norm_l2(V(((double[]){DBL_MAX}),1),&out)==VMAR_NA_OK&&bits_equal(out,DBL_MAX));
TEST("A-edge-tie-overflow",vmar_na_dot(V(((double[]){DBL_MAX,0x1p970}),2),V(((double[]){1,1}),2),&out)==VMAR_NA_ERR_RANGE&&bits_equal(out,DBL_MAX));
TEST("A-edge-below-overflow",vmar_na_dot(V(((double[]){DBL_MAX,0x1p969}),2),V(((double[]){1,1}),2),&out)==VMAR_NA_OK&&bits_equal(out,DBL_MAX));
TEST("A-edge-negative-underflow",vmar_na_dot(V(((double[]){-DBL_TRUE_MIN}),1),V(((double[]){0.5}),1),&out)==VMAR_NA_OK&&bits_equal(out,-0.0));
TEST("A-edge-distance-extreme",vmar_na_distance_l2(V(((double[]){DBL_MAX}),1),V(((double[]){DBL_MAX}),1),&out)==VMAR_NA_OK&&bits_equal(out,0));
return finish();}
