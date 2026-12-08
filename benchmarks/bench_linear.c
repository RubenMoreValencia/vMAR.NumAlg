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
#define P(a,n) ((vmar_na_perm){a,n,n})
#define PO(a,n) ((vmar_na_perm_mut){a,n,n})
#define RP ((vmar_na_rank_policy){0,1e-12})
#define GO(e) do{vmar_na_status s=(e);if(s!=VMAR_NA_OK){fprintf(stderr,"benchmark status %d: %s\n",(int)s,#e);exit(2);}}while(0)
typedef struct {size_t m,n,p,k;double *a,*f,*q,*tau,*rhs,*x,*out,*initial;size_t *perm;vmar_na_work w;double rc;vmar_na_quality quality;} context;
enum kind {LU,CHOL,LU_SOLVE,CHOL_SOLVE,QR,LS,COND,QUALITY,REFINE};
static double now(void){struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t))exit(2);return (double)t.tv_sec+1e-9*t.tv_nsec;}
static int cmp(const void *a,const void *b){double x=*(const double*)a,y=*(const double*)b;return (x>y)-(x<y);}
static void *alloc(size_t n,size_t width){void *p=calloc(n,width);if(!p)exit(2);return p;}
static context make(size_t m,size_t n,size_t p){context c={0};c.m=m;c.n=n;c.p=p;c.k=m<n?m:n;c.a=alloc(m*n,sizeof(double));c.f=alloc(m*n,sizeof(double));c.q=alloc(m*c.k,sizeof(double));c.tau=alloc(c.k,sizeof(double));c.rhs=alloc(m*p,sizeof(double));c.x=alloc(n*p,sizeof(double));c.out=alloc(n*p,sizeof(double));c.initial=alloc(n,sizeof(double));c.perm=alloc(n,sizeof(size_t));size_t d,i;GO(vmar_nab_workspace_required(m,n,p,&d,&i));c.w=(vmar_na_work){{alloc(d,sizeof(double)),d},alloc(i,sizeof(size_t)),i};return c;}
static void destroy(context c){free(c.a);free(c.f);free(c.q);free(c.tau);free(c.rhs);free(c.x);free(c.out);free(c.initial);free(c.perm);free(c.w.real.data);free(c.w.index);}
static void workspace(context *c,size_t p){size_t d,i;GO(vmar_nab_workspace_required(c->m,c->n,p,&d,&i));free(c->w.real.data);free(c->w.index);c->w=(vmar_na_work){{alloc(d,sizeof(double)),d},alloc(i,sizeof(size_t)),i};}
static void data(context *c,int square){for(size_t i=0;i<c->m;i++)for(size_t j=0;j<c->n;j++){double u=(i+j)%2?-1:1;c->a[i*c->n+j]=square?u+(i==j?4:0):i==j?(double)c->k+4:((double)((i*13+j*7)%17)-8)/16;}for(size_t i=0;i<c->n;i++)for(size_t j=0;j<c->p;j++)c->x[i*c->p+j]=((double)((i+j)%7)-3)/4;for(size_t i=0;i<c->m;i++)for(size_t j=0;j<c->p;j++){double s=0;for(size_t k=0;k<c->n;k++)s+=c->a[i*c->n+k]*c->x[k*c->p+j];c->rhs[i*c->p+j]=s;}for(size_t i=0;i<c->n;i++)c->initial[i]=c->x[i*c->p]+(i==0?1./16:0);}
static void run(context *c,enum kind op){size_t m=c->m,n=c->n,p=c->p;vmar_na_work w=c->w;switch(op){case LU:GO(vmar_nab_lu(M(c->a,n,n),MO(c->f,n,n),PO(c->perm,n),w));break;case CHOL:GO(vmar_nab_cholesky(M(c->a,n,n),MO(c->f,n,n),w));break;case LU_SOLVE:GO(vmar_nab_lu_solve(M(c->f,n,n),P(c->perm,n),M(c->rhs,n,p),MO(c->out,n,p),w));break;case CHOL_SOLVE:GO(vmar_nab_cholesky_solve(M(c->f,n,n),M(c->rhs,n,p),MO(c->out,n,p),w));break;case QR:GO(vmar_nab_qrcp(M(c->a,m,n),MO(c->f,m,n),VO(c->tau,c->k),PO(c->perm,n),w));break;case LS:GO(vmar_nab_lstsq(M(c->f,m,n),V(c->tau,c->k),P(c->perm,n),RP,M(c->rhs,m,p),MO(c->out,n,p),w));break;case COND:GO(vmar_nab_lu_rcond_inf(M(c->a,n,n),M(c->f,n,n),P(c->perm,n),&c->rc,w));break;case QUALITY:GO(vmar_nab_solution_quality(M(c->a,n,n),V(c->initial,n),V(c->rhs,n),&c->quality,w));break;case REFINE:GO(vmar_nab_lu_refine(M(c->a,n,n),M(c->f,n,n),P(c->perm,n),V(c->rhs,n),V(c->initial,n),(vmar_na_refine_config){0,0,1},VO(c->out,n),&c->quality,w));break;}}
static double normA(context *c){double v=0;for(size_t i=0;i<c->m;i++){double s=0;for(size_t j=0;j<c->n;j++)s+=fabs(c->a[i*c->n+j]);v=fmax(v,s);}return v;}
static double factor_error(context *c,enum kind op){size_t m=c->m,n=c->n,k=c->k;double mx=0;for(size_t i=0;i<m;i++){double sum=0;for(size_t j=0;j<n;j++){double s=0;for(size_t h=0;h<k;h++){double l=op==LU?(i==h?1:i>h?c->f[i*n+h]:0):op==CHOL?c->f[i*n+h]:c->q[i*k+h];double u=op==CHOL?c->f[j*n+h]:h<=j?c->f[h*n+j]:0;s+=l*u;}double a=op==LU?c->a[c->perm[i]*n+j]:op==QR?c->a[i*n+c->perm[j]]:c->a[i*n+j];sum+=fabs(s-a);}mx=fmax(mx,sum);}return mx/normA(c);}
static double orth_error(context *c){double mx=0;for(size_t i=0;i<c->k;i++){double sum=0;for(size_t j=0;j<c->k;j++){double s=0;for(size_t h=0;h<c->m;h++)s+=c->q[h*c->k+i]*c->q[h*c->k+j];sum+=fabs(s-(i==j));}mx=fmax(mx,sum);}return mx;}
static double solve_error(context *c){double mx=0;for(size_t i=0;i<c->n*c->p;i++)mx=fmax(mx,fabs(c->out[i]-c->x[i]));return mx;}
static void measure(context *c,enum kind op,const char *name){double dt[20];for(int j=-5;j<20;j++){double t=now();run(c,op);double d=now()-t;if(j>=0)dt[j]=d;}qsort(dt,20,sizeof(double),cmp);size_t m=c->m,n=c->n,p=c->p,used=0,ix=0;double a=0,b=0;const char *an="",*bn="";double tol=100*fmax(m,n)*0x1p-53;
 if(op==LU||op==CHOL||op==QR){if(op==QR)GO(vmar_nab_qr_form_q(M(c->f,m,n),V(c->tau,c->k),MO(c->q,m,c->k),c->w));a=factor_error(c,op);an="reconstruction_inf";if(op==QR){b=orth_error(c);bn="orthogonality_inf";used=m*n+c->k+m;ix=n;}else{used=n*n;ix=op==LU?n:0;}if(!(a<=tol&&b<=tol)){fprintf(stderr,"factor benchmark invariant failure %s %zu %zu %.17g %.17g\n",name,m,n,a,b);exit(3);}}
 else if(op==LU_SOLVE||op==CHOL_SOLVE||op==LS||op==REFINE){a=solve_error(c);an="max_abs_solution_error";used=op==LS?m*p+n*p:op==REFINE?4*n:n*p;if(op==REFINE){b=c->quality.eta_inf;bn="eta_inf";}if(!(a<=tol*4)){fprintf(stderr,"solve benchmark invariant failure %s %zu %.17g\n",name,n,a);exit(3);}}
 else if(op==COND){double expected=4./(4.+2.*n-2.);a=fabs(c->rc/expected-1);an="rcond_relative_error";used=3*n;if(!(a<=tol*4))exit(3);}
 else if(op==QUALITY){a=c->quality.eta_inf;an="eta_inf";b=c->quality.berr;bn="berr";}
 printf("%s,%zu,%zu,%zu,%.9g,%.9g,%zu,%zu,%zu,%zu,%s,%.17g,%s,%.17g\n",name,m,n,p,(dt[9]+dt[10])/2,dt[18],c->w.real.capacity*sizeof(double),c->w.index_capacity*sizeof(size_t),used,ix,an,a,bn,b);fflush(stdout);}
int main(void){size_t sizes[]={8,32,128,256};size_t max=256,diagmax=256;const char *s=getenv("NA_BENCH_MAX"),*d=getenv("NA_BENCH_DIAG_MAX");if(s)max=strtoul(s,NULL,10);if(d)diagmax=strtoul(d,NULL,10);puts("operation,m,n,p,median_s,p95_s,workspace_real_bytes,workspace_index_bytes,used_doubles,used_indices,metric1,metric1_value,metric2,metric2_value");
 for(size_t z=0;z<4;z++){size_t n=sizes[z];if(n>max)continue;context c=make(n,n,1);data(&c,1);measure(&c,LU,"lu");if(n<=diagmax){measure(&c,COND,"rcond_inf");measure(&c,QUALITY,"solution_quality");measure(&c,REFINE,"refine_1");}measure(&c,LU_SOLVE,"lu_solve");measure(&c,CHOL,"cholesky");measure(&c,CHOL_SOLVE,"cholesky_solve");destroy(c);
 c=make(n,n,8);data(&c,1);workspace(&c,1);run(&c,LU);workspace(&c,8);measure(&c,LU_SOLVE,"lu_solve");workspace(&c,1);run(&c,CHOL);workspace(&c,8);measure(&c,CHOL_SOLVE,"cholesky_solve");destroy(c);
 c=make(2*n,n,1);data(&c,0);measure(&c,QR,"qrcp_tall");measure(&c,LS,"lstsq");destroy(c);
 c=make(2*n,n,8);data(&c,0);workspace(&c,1);run(&c,QR);workspace(&c,8);measure(&c,LS,"lstsq");destroy(c);
 c=make(n,2*n,1);data(&c,0);measure(&c,QR,"qrcp_wide");destroy(c);
 }return 0;}
