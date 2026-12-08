#define _POSIX_C_SOURCE 200809L
#include <vmar_numalg/numalg.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <stdint.h>
#include <float.h>
#define V(a,n) ((vmar_na_vec){a,n,1,n})
#define M(a,n) ((vmar_na_mat){a,n,n,n,1,n*n})
#define MO(a,n) ((vmar_na_mat_mut){a,n,n,n,1,n*n})
static volatile double sink;
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (double)t.tv_sec+1e-9*(double)t.tv_nsec;}
static int compare(const void*a,const void*b){double x=*(const double*)a,y=*(const double*)b;return (x>y)-(x<y);}
static double direct(const double*x,const double*y,size_t n){double s=0;for(size_t i=0;i<n;i++)s+=x[i]*y[i];return s;}
static double comp(const double*x,const double*y,size_t n){double s=0,c=0;for(size_t i=0;i<n;i++){double p=x[i]*y[i],t=s+p;c+=fabs(s)>=fabs(p)?(s-t)+p:(p-t)+s;s=t;}return s+c;}
static double norm(const double*x,size_t n,int mode){double s=0;for(size_t i=0;i<n;i++)s=mode?hypot(s,x[i]):s+x[i]*x[i];return mode?s:sqrt(s);}
static double runvec(const double*x,const double*y,size_t n,int op,int mode){double s;if(mode==2){vmar_na_status st=op?vmar_na_norm_l2(V(x,n),&s):vmar_na_dot(V(x,n),V(y,n),&s);if(st!=VMAR_NA_OK)exit(2);}else s=op?norm(x,n,mode):mode?comp(x,y,n):direct(x,y,n);return s;}
static void stats(const char*op,size_t n,int mode,double *dt,size_t workspace,double err){qsort(dt,20,sizeof(double),compare);printf("%s,%zu,%s,%.9g,%.9g,%zu,%.17g\n",op,n,(const char*[]){"direct","stable","exact"}[mode],(dt[9]+dt[10])/2,dt[18],workspace,err);}
int main(void){puts("op,n,profile,median_s,p95_s,workspace_bytes,max_abs_error");size_t sizes[]={16,128,1024,16384};for(size_t z=0;z<4;z++){size_t n=sizes[z];double*x=malloc(n*8),*y=malloc(n*8);if(!x||!y)return 2;for(size_t i=0;i<n;i++){x[i]=(double)((int)(i%13)-6)/8;y[i]=(double)((int)(i%7)-3)/8;}for(int op=0;op<2;op++){double expected=runvec(x,y,n,op,2);for(int mode=0;mode<3;mode++){double dt[20],v=0;size_t reps=n<=128?100:10;for(int j=-5;j<20;j++){double t=now();for(size_t r=0;r<reps;r++){v=runvec(x,y,n,op,mode);sink=v;}if(j>=0)dt[j]=(now()-t)/(double)reps;}stats(op?"norm2":"dot",n,mode,dt,0,fabs(v-expected));}}free(x);free(y);}
size_t ms[]={8,32,128};for(size_t z=0;z<3;z++){size_t n=ms[z],nn=n*n;double*a=malloc(nn*8),*b=malloc(nn*8),*bt=malloc(nn*8),*o=malloc(nn*8),*w=malloc(nn*8),*ref=malloc(nn*8);if(!a||!b||!bt||!o||!w||!ref)return 2;for(size_t i=0;i<nn;i++){a[i]=(double)((int)(i%13)-6)/8;b[i]=(double)((int)(i%7)-3)/8;}for(size_t i=0;i<n;i++)for(size_t j=0;j<n;j++)bt[j*n+i]=b[i*n+j];if(vmar_na_gemm(M(a,n),M(b,n),MO(ref,n),(vmar_na_workspace){w,nn}))return 2;for(int mode=0;mode<3;mode++){double dt[20],err=0;for(int j=-5;j<20;j++){double t=now();if(mode==2){if(vmar_na_gemm(M(a,n),M(b,n),MO(o,n),(vmar_na_workspace){w,nn}))return 2;}else for(size_t i=0;i<n;i++)for(size_t k=0;k<n;k++)o[i*n+k]=mode?comp(a+i*n,bt+k*n,n):direct(a+i*n,bt+k*n,n);sink=o[0];if(j>=0)dt[j]=now()-t;}for(size_t i=0;i<nn;i++)if(fabs(o[i]-ref[i])>err)err=fabs(o[i]-ref[i]);stats("gemm",n,mode,dt,nn*8,err);}free(a);free(b);free(bt);free(o);free(w);free(ref);}return 0;}
