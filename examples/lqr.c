/* External consumer: continuous double integrator, Q = I, R = [1]. */
#include <vmar_numalg/dynamics.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
int main(void){
    const double data[]={0,1,0,0, 0,1, 1,0,0,1, 1};
    size_t sizes[4];
    if(vmar_nah_layout(VMAR_NAH_CARE,2,1,sizes)!=VMAR_NA_OK)return 1;
    double result[12];
    vmar_na_work w={{calloc(sizes[2],sizeof(double)),sizes[2]},
                     calloc(sizes[3],sizeof(size_t)),sizes[3]};
    int status=vmar_nah_run(VMAR_NAH_CARE,2,1,4096,data,11,result,12,w);
    free(w.real.data);free(w.index);
    if(status)return status;
    printf("K = [%.15g, %.15g], margin = %.15g, residual = %.3g\n",
        result[4],result[5],result[11],result[8]);
    return !(fabs(result[4]-1)<1e-12 && fabs(result[5]-sqrt(3))<1e-12
              && result[11]>0 && result[8]<1e-12);
}
