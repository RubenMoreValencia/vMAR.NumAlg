#include <vmar_numalg/numalg.h>
#include <stdio.h>
#include "hilbert_inputs.h"
#define M(a,m,n) ((vmar_na_mat){a,m,n,n,1,(m)*(n)})
#define MO(a,m,n) ((vmar_na_mat_mut){a,m,n,n,1,(m)*(n)})
#define V(a,n) ((vmar_na_vec){a,n,1,n})
#define VO(a,n) ((vmar_na_vec_mut){a,n,1,n})
#define P(a,n) ((vmar_na_perm){a,n,n})
#define PO(a,n) ((vmar_na_perm_mut){a,n,n})
#define GO(e) do { vmar_na_status s=(e);if(s!=VMAR_NA_OK){fprintf(stderr,"%s: %d\n",#e,(int)s);return 1;} }while(0)
static void emit(size_t n,const char *method,const double *x,vmar_na_quality q){for(size_t j=0;j<n;j++)printf("%zu,%s,%zu,%.17g,%.17g,%.17g,%.17g,%zu,%u,%u\n",n,method,j,x[j],q.eta_inf,q.berr,q.rcond_inf,q.iterations,(unsigned)q.warnings,(unsigned)q.available);}
int main(void){puts("n,method,index,x,eta,berr,rcond,accepted,warnings,available");size_t ns[]={3,6,10};const double *as[]={h3,h6,h10},*bs[]={b3,b6,b10};for(size_t h=0;h<3;h++){size_t n=ns[h],p[10],ix[256];double work[4096],lu[100],z[10],u[10];vmar_na_work w={{work,4096},ix,256};vmar_na_quality q;
 GO(vmar_nab_lu(M(as[h],n,n),MO(lu,n,n),PO(p,n),w));GO(vmar_nab_lu_solve(M(lu,n,n),P(p,n),M(bs[h],n,1),MO(z,n,1),w));GO(vmar_nab_solution_quality(M(as[h],n,n),V(z,n),V(bs[h],n),&q,w));GO(vmar_nab_lu_rcond_inf(M(as[h],n,n),M(lu,n,n),P(p,n),&q.rcond_inf,w));q.available|=VMAR_NA_HAS_RCOND;emit(n,"initial",z,q);
 GO(vmar_nab_lu_refine(M(as[h],n,n),M(lu,n,n),P(p,n),V(bs[h],n),V(z,n),(vmar_na_refine_config){0,0,1},VO(u,n),&q,w));emit(n,"refine1",u,q);
 GO(vmar_nab_lu_refine(M(as[h],n,n),M(lu,n,n),P(p,n),V(bs[h],n),V(z,n),(vmar_na_refine_config){0,0,8},VO(u,n),&q,w));emit(n,"refine8",u,q);
 }return 0;}
