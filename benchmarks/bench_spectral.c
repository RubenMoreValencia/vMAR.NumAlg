#define _POSIX_C_SOURCE 200809L
#include <vmar_numalg/numalg.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>
#include <string.h>
#define M(a,m,n) ((vmar_na_mat){a,m,n,n,1,(m)*(n)})
#define MO(a,m,n) ((vmar_na_mat_mut){a,m,n,n,1,(m)*(n)})
#define V(a,n) ((vmar_na_vec){a,n,1,n})
#define VO(a,n) ((vmar_na_vec_mut){a,n,1,n})
#define CFG ((vmar_na_spectral_config){8*0x1p-53,100})
#define POL ((vmar_na_rank_policy){0,1e-12})
#define GO(e) do{vmar_na_status st=(e);if(st!=VMAR_NA_OK){fprintf(stderr,"benchmark status %d: %s\n",(int)st,#e);exit(2);}}while(0)
static double now(void){struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t))exit(2);return (double)t.tv_sec+1e-9*t.tv_nsec;}
static int cmp(const void *a,const void *b){double x=*(const double*)a,y=*(const double*)b;return (x>y)-(x<y);}
static void *alloc(size_t n,size_t width){void *p=calloc(n,width);if(!p)exit(2);return p;}
static vmar_na_work work(size_t m,size_t n,size_t p){size_t d,i;GO(vmar_nac_workspace_required(m,n,p,&d,&i));return (vmar_na_work){{alloc(d,sizeof(double)),d},alloc(i,sizeof(size_t)),i};}
static void freework(vmar_na_work w){free(w.real.data);free(w.index);}
static void stats(const char*op,size_t m,size_t n,size_t p,double *times,vmar_na_work w,vmar_na_spectral_quality q,double metric,size_t used){qsort(times,20,sizeof(double),cmp);printf("%s,%zu,%zu,%zu,5,20,%.9g,%.9g,%zu,%zu,%zu,%zu,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g\n",op,m,n,p,(times[9]+times[10])/2,times[18],w.real.capacity*sizeof(double),w.index_capacity*sizeof(size_t),used,q.sweeps,q.reconstruction,q.orthogonality_left,q.orthogonality_right,q.residual_left,q.residual_right,metric);fflush(stdout);}
static void run(size_t m,size_t n,int eigen){size_t k=m<n?m:n;double *a=alloc(m*n,sizeof(double)),*u=alloc(m*k,sizeof(double)),*s=alloc(k,sizeof(double)),*v=alloc(k*n,sizeof(double));double times[20];vmar_na_work w=work(m,n,1);vmar_na_spectral_quality q={0};
 for(size_t i=0;i<m;i++)for(size_t j=0;j<n;j++){double t=eigen?((double)((i+j+i*j)%19)-9)/64:((double)((i*13+j*7+i*j)%23)-11)/64;a[i*n+j]=t+(i==j?(double)(k+2)+(double)i/16:0);}
 for(int j=-5;j<20;j++){double t=now();if(eigen){GO(vmar_nac_eigh(M(a,m,n),CFG,VO(s,k),MO(u,m,k),&q,w));}else{GO(vmar_nac_svd(M(a,m,n),CFG,MO(u,m,k),VO(s,k),MO(v,k,n),&q,w));}double e=now()-t;if(j>=0)times[j]=e;}
 size_t max=m>n?m:n;size_t used=eigen?2*n*n+n:max*k+k*k+k+max+k*n;stats(eigen?"eigh":m==n?"svd_square":m>n?"svd_tall":"svd_wide",m,n,1,times,w,q,0,used);freework(w);
 if(!eigen){size_t p=8;double *b=alloc(m*p,sizeof(double)),*x=alloc(n*p,sizeof(double)),*y=alloc(m*p,sizeof(double));for(size_t i=0;i<m*p;i++)b[i]=((double)(i%17)-8)/16;w=work(m,n,p);for(int j=-5;j<20;j++){double t=now();GO(vmar_nac_tikhonov(M(u,m,k),V(s,k),M(v,k,n),.01,M(b,m,p),MO(x,n,p),w));double e=now()-t;if(j>=0)times[j]=e;}
 double residual=0;for(size_t i=0;i<m;i++)for(size_t j=0;j<p;j++){double z=-b[i*p+j];for(size_t h=0;h<n;h++)z+=a[i*n+h]*x[h*p+j];residual+=z*z;}stats("tikhonov_reuse",m,n,p,times,w,(vmar_na_spectral_quality){0},sqrt(residual),n*p+4*k*p);
 for(int j=-5;j<20;j++){double t=now();GO(vmar_nac_project(M(u,m,k),V(s,k),M(v,k,n),POL,VMAR_NA_COL,M(b,m,p),MO(y,m,p),w));double e=now()-t;if(j>=0)times[j]=e;}
 double er=0;for(size_t i=0;i<m*p;i++){double z=b[i]-y[i];er+=z*z;}stats("project_col_reuse",m,n,p,times,w,(vmar_na_spectral_quality){0},sqrt(er),m*p+4*k*p);free(b);free(x);free(y);freework(w);}
 free(a);free(u);free(s);free(v);}
int main(void){size_t sizes[]={8,32,128,256};size_t max=32;const char *s=getenv("NA_BENCH_C_MAX");if(s)max=strtoul(s,NULL,10);puts("operation,m,n,p,warmups,repetitions,median_s,p95_s,workspace_real_bytes,workspace_index_bytes,used_doubles,sweeps,reconstruction,orth_left,orth_right,residual_left,residual_right,rhs_residual_norm");for(size_t j=0;j<4;j++){size_t n=sizes[j];if(n>max)continue;run(n,n,1);run(n,n,0);run(2*n,n,0);run(n,2*n,0);}return 0;}
