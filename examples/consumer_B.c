#include <vmar_numalg/numalg.h>
#include <stdio.h>
#include <float.h>
#include <math.h>
#define V(a,n) ((vmar_na_vec){a,n,1,n})
#define VO(a,n) ((vmar_na_vec_mut){a,n,1,n})
#define M(a,m,n) ((vmar_na_mat){a,m,n,n,1,(m)*(n)})
#define MO(a,m,n) ((vmar_na_mat_mut){a,m,n,n,1,(m)*(n)})
#define P(a,n) ((vmar_na_perm){a,n,n})
#define PO(a,n) ((vmar_na_perm_mut){a,n,n})
#define RP ((vmar_na_rank_policy){0,1e-12})
#define W ((vmar_na_work){{work,4096},index,256})
#define GO(e) do{vmar_na_status s=(e);if(s!=VMAR_NA_OK){fprintf(stderr,"%s: %d\n",#e,(int)s);return 1;}}while(0)
static void row(const char *id,const double *x,size_t n){for(size_t i=0;i<n;i++)printf("%s,%zu,%.17g\n",id,i,x[i]);}
int main(void){double work[4096],l[]={2,0,0,3,1,0,1,-1,4},b[]={4,7,9},bt[]={9,-1,8},a[]={0,2,1,3},rhs[]={4,7},f[25],q[25],tau[5],o[25],t[25];size_t index[256],p[5];vmar_na_logdet det;vmar_na_quality quality;
 puts("id,index,value");GO(vmar_nab_tri_solve(M(l,3,3),VMAR_NA_LOWER,0,VMAR_NA_NO_TRANS,M(b,3,1),MO(o,3,1),W));row("B01",o,3);
 GO(vmar_nab_tri_solve(M(l,3,3),VMAR_NA_LOWER,0,VMAR_NA_TRANS,M(bt,3,1),MO(o,3,1),W));row("B02",o,3);
 GO(vmar_nab_lu(M(a,2,2),MO(f,2,2),PO(p,2),W));GO(vmar_nab_lu_solve(M(f,2,2),P(p,2),M(rhs,2,1),MO(o,2,1),W));row("B03",o,2);GO(vmar_nab_lu_solve(M(f,2,2),P(p,2),M(a,2,2),MO(o,2,2),W));row("B04",o,4);GO(vmar_nab_lu_logdet(M(f,2,2),P(p,2),&det,W));double dv[]={det.sign,det.logabs};
 double design[]={1,0,1,1,1,2},y[]={1,2,2};GO(vmar_nab_qrcp(M(design,3,2),MO(f,3,2),VO(tau,2),PO(p,2),W));GO(vmar_nab_qr_form_q(M(f,3,2),V(tau,2),MO(q,3,2),W));
 for(size_t i=0;i<3;i++)for(size_t j=0;j<2;j++){double s=0;for(size_t k=0;k<=j;k++)s+=q[i*2+k]*f[k*2+j];o[i*2+p[j]]=s;}
 row("B05",o,6);
 for(size_t i=0;i<2;i++)for(size_t j=0;j<2;j++){o[i*2+j]=0;for(size_t k=0;k<3;k++)o[i*2+j]+=q[k*2+i]*q[k*2+j];}
 row("B06",o,4);
 GO(vmar_nab_lstsq(M(f,3,2),V(tau,2),P(p,2),RP,M(y,3,1),MO(o,2,1),W));row("B07",o,2);for(size_t i=0;i<3;i++)t[i]=y[i]-o[0]-i*o[1];double station[]={t[0]+t[1]+t[2],t[1]+2*t[2]};row("B08",station,2);
 double c[]={4,2,2,3};GO(vmar_nab_cholesky(M(c,2,2),MO(f,2,2),W));for(size_t i=0;i<2;i++)for(size_t j=0;j<2;j++)o[i*2+j]=f[i*2]*f[j*2]+f[i*2+1]*f[j*2+1];row("B09",o,4);row("B10",dv,2);
 double vand[25],vr[]={0,1,0,0,0};for(size_t j=0;j<5;j++){double v=(double)j-2;vand[j]=1;for(size_t i=1;i<5;i++)vand[i*5+j]=vand[(i-1)*5+j]*v;}GO(vmar_nab_lu(M(vand,5,5),MO(t,5,5),PO(p,5),W));GO(vmar_nab_lu_solve(M(t,5,5),P(p,5),M(vr,5,1),MO(o,5,1),W));row("B11",o,5);
 double cb[]={8,8};GO(vmar_nab_cholesky_solve(M(f,2,2),M(cb,2,1),MO(o,2,1),W));row("B12",o,2);
 double d[]={1,0,0,1e-6};GO(vmar_nab_lu(M(d,2,2),MO(f,2,2),PO(p,2),W));GO(vmar_nab_lu_rcond_inf(M(d,2,2),M(f,2,2),P(p,2),o,W));row("B13",o,1);
 double dd[]={1,0,0,2},xx[]={1,1},bb[]={2,1};GO(vmar_nab_solution_quality(M(dd,2,2),V(xx,2),V(bb,2),&quality,W));double met[]={quality.eta_inf,quality.berr};row("B14",met,2);
 double ra[]={4,1,1,3},rb[]={6,7},initial[]={0,0};GO(vmar_nab_lu(M(ra,2,2),MO(f,2,2),PO(p,2),W));GO(vmar_nab_lu_refine(M(ra,2,2),M(f,2,2),P(p,2),V(rb,2),V(initial,2),(vmar_na_refine_config){0,0,4},VO(o,2),&quality,W));row("B15",o,2);
 return 0;}
