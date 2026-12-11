#include <vmar_numalg/dynamics.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define TEST(e) do{if(!(e)){fprintf(stderr,"line %d: %s\n",__LINE__,#e);return 1;}}while(0)
int main(void){
    size_t sz[4];
    TEST(vmar_nah_layout(1,SIZE_MAX,SIZE_MAX,sz)==VMAR_NA_ERR_CAPACITY);
    TEST(vmar_nah_layout(8,0,1,sz)==VMAR_NA_ERR_DIMENSION);
    for(int op=1;op<=8;op++){
        size_t n=3,m=(op>=7||op==3||op==4)?2:n;
        TEST(vmar_nah_layout(op,n,m,sz)==0);
        size_t ni=sz[0],no=sz[1];
        double *a=calloc(ni,sizeof(double)),*y=calloc(no,sizeof(double));
        vmar_na_work w={{calloc(sz[2],sizeof(double)),sz[2]},calloc(sz[3],sizeof(size_t)),sz[3]};
        TEST(a&&y&&w.real.data&&w.index);
        for(size_t i=0;i<n;i++)a[i*n+i]=-.5;
        a[1]=.2;a[3]=-.3;a[5]=.1;a[7]=.1;
        if(op==3||op==4){a[10]=.2;a[11]=-.2; a[13]=1;}
        if(op==5||op==6||op>=7){
            size_t off=9+(op>=7?n*m:0);
            for(size_t i=0;i<n;i++)a[off+i*n+i]=1;
            if(op>=7){a[9]=1;a[12]=1;a[off+9]=1;a[off+12]=1;}
        }
        for(size_t i=0;i<no;i++)y[i]=77;
        TEST(vmar_nah_run(op,n,m,4096,a,ni,y,no-1,w)==VMAR_NA_ERR_CAPACITY);
        TEST(vmar_nah_run(op,n,m,4096,a,ni,a,no,w)==VMAR_NA_ERR_ALIAS);
        w.real.capacity--;
        TEST(vmar_nah_run(op,n,m,4096,a,ni,y,no,w)==VMAR_NA_ERR_WORKSPACE);
        w.real.capacity++;
        a[0]=NAN;
        TEST(vmar_nah_run(op,n,m,4096,a,ni,y,no,w)==VMAR_NA_ERR_NONFINITE);
        a[0]=-.5;
        if(op==1||op>=7)TEST(vmar_nah_run(op,n,m,1,a,ni,y,no,w)==VMAR_NA_ERR_NO_CONVERGENCE);
        for(size_t i=0;i<no;i++)TEST(y[i]==77);
        TEST(vmar_nah_run(op,n,m,4096,a,ni,y,no,w)==0);
        TEST(y[no-4]<1e-9);
        if(op>=7)TEST(y[no-1]>0);
        free(a);free(y);free(w.real.data);free(w.index);
    }
    double in[]={1,1,1,1},out[8]={0};
    int32_t req[]={10000,7,1,1,512,4,8},status=-1;
    vmar_nah_ffi_v1(req,in,out,&status);
    TEST(!status&&fabs(out[0]-1-sqrt(2))<1e-12);
    req[1]=8;
    vmar_nah_ffi_v1(req,in,out,&status);
    TEST(!status&&fabs(out[0]-(1+sqrt(5))/2)<1e-12);
    puts("NA-H01..04 transactional and LQR tests OK");
    return 0;
}
