/* Three algebraic contexts, one real C23 engine. No new native symbols. */
#include <stdio.h>
#include <vmar_numalg/numalg.h>
int main(void) {
    const int context[]={-1,0,1};
    for(size_t k=0;k<3;k++) {
        double s=context[k];
        double a[]={2,s*3,3,2}, b[]={1,-2}, z[2], work[2];
        vmar_na_status st=vmar_na_gemm((vmar_na_mat){a,2,2,2,1,4},
            (vmar_na_mat){b,2,1,1,1,2},(vmar_na_mat_mut){z,2,1,1,1,2},
            (vmar_na_workspace){work,2});
        if(st || z[0]!=2-6*s || z[1]!=-1) return 1;
        printf("s=%d: (%.17g,%.17g) PASS\n",context[k],z[0],z[1]);
    }
    return 0;
}
