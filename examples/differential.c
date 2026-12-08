/* Independent native consumer: one value, two tangents. */
#include <vmar_numalg/numalg.h>
#include <stdio.h>
#include <stdlib.h>
int main(void){
    int32_t r[6]={VMAR_AD_UNARY,1,1,1,VMAR_AD_SIN,2};
    size_t z[5]; if(vmar_na_ad_layout(r,z)!=VMAR_NA_OK)return 1;
    double a[]={0.5,1.,-2.},out[3];
    double *w=malloc(z[3]*sizeof *w); if(!w)return 2;
    vmar_na_status st=vmar_na_ad_run(r,a,3,NULL,0,out,3,(vmar_na_work){{w,z[3]},NULL,0});
    free(w);if(st!=VMAR_NA_OK)return 3;
    printf("sin(0.5)=%.17g; tangents %.17g %.17g\n",out[0],out[1],out[2]);return 0;
}
