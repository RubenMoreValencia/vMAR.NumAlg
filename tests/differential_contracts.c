#include <vmar_numalg/numalg.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define REQUIRE(x) do{if(!(x)){fprintf(stderr,"failure line %d\n",__LINE__);return 1;}}while(0)
int main(void){
    int32_t req[6]={4,1,1,1,-1,1};size_t z[5];double a[]={2,3},b[]={1,-2},out[]={-99,-99},w[4]={0};
    REQUIRE(vmar_na_ad_layout(req,z)==VMAR_NA_OK&&z[0]==2&&z[2]==2&&z[3]==2);
    vmar_na_work work={{w,2},NULL,0};
    REQUIRE(vmar_na_ad_run(req,a,2,b,2,out,2,work)==VMAR_NA_OK&&out[0]==8&&out[1]==-1);
    REQUIRE(vmar_na_ad_run(req,a,1,b,2,out,2,work)==VMAR_NA_ERR_CAPACITY);
    REQUIRE(vmar_na_ad_run(req,a,2,b,2,a,2,work)==VMAR_NA_ERR_ALIAS);
    REQUIRE(vmar_na_ad_run(req,a,2,b,2,out,2,(vmar_na_work){{w,1},NULL,0})==VMAR_NA_ERR_WORKSPACE);
    a[0]=NAN;REQUIRE(vmar_na_ad_run(req,a,2,b,2,out,2,work)==VMAR_NA_ERR_NONFINITE&&out[0]==8&&out[1]==-1);a[0]=2;
    req[0]=5;req[4]=0;b[0]=0;b[1]=1;REQUIRE(vmar_na_ad_run(req,a,2,b,2,out,2,work)==VMAR_NA_ERR_ZERO_PIVOT&&out[0]==8);
    int32_t sz[3],st;double resources[3];req[0]=4;req[4]=-1;b[0]=1;b[1]=-2;
    vmar_na_ad_ffi_layout(req,sz,resources,&st);REQUIRE(st==0&&resources[2]==64);
    vmar_na_ad_ffi_run(req,sz,a,b,out,&st);REQUIRE(st==0&&out[0]==8);
    sz[0]--;vmar_na_ad_ffi_run(req,sz,a,b,out,&st);REQUIRE(st==3&&out[0]==8);
    req[1]=100000;req[2]=100000;req[3]=100000;vmar_na_ad_ffi_layout(req,sz,resources,&st);REQUIRE(st==16);
    req[0]=9;req[1]=3;req[2]=2;req[3]=1;req[4]=0;vmar_na_ad_ffi_layout(req,sz,resources,&st);REQUIRE(st==0&&sz[2]==10);
    double A[]={1,8,2,3,3,4},o[10];vmar_na_ad_ffi_run(req,sz,A,NULL,o,&st);REQUIRE(st==0&&o[6]>0&&o[9]>0&&o[8]==0);
    for(size_t i=0;i<3;i++)for(size_t j=0;j<2;j++)REQUIRE(fabs(o[i*2]*o[6+j]+o[i*2+1]*o[8+j]-A[i*2+j])<1e-12);
    puts("NA-AD-01 native: capacity, alias, atomicity, resource limit, exact product, unpivoted QR PASS");return 0;
}
