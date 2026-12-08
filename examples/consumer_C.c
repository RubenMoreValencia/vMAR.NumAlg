#include <vmar_numalg/numalg.h>
#include <stdio.h>
#include <math.h>
#define V(a,n) ((vmar_na_vec){a,n,1,n})
#define VO(a,n) ((vmar_na_vec_mut){a,n,1,n})
#define M(a,m,n) ((vmar_na_mat){a,m,n,n,1,(m)*(n)})
#define MO(a,m,n) ((vmar_na_mat_mut){a,m,n,n,1,(m)*(n)})
#define W ((vmar_na_work){{work,8192},index,256})
#define CFG ((vmar_na_spectral_config){8*0x1p-53,100})
#define POL ((vmar_na_rank_policy){0,1e-14})
#define GO(e) do{vmar_na_status st=(e);if(st!=VMAR_NA_OK){fprintf(stderr,"%s: %d\n",#e,(int)st);return 1;}}while(0)
static void row(const char *id,const double *x,size_t n){for(size_t i=0;i<n;i++)printf("%s,%zu,%.17g\n",id,i,x[i]);}
int main(void){double work[8192],a[]={4,3,3,10},u[12],s[4],v[12],x[16],b[]={1,0,1},q[16],z[16];size_t index[256];vmar_na_spectral_quality d;vmar_na_rank_info r;
 puts("id,index,value");GO(vmar_nac_eigh(M(a,2,2),CFG,VO(s,2),MO(q,2,2),&d,W));row("C01",s,2);double qe[]={d.residual_left,d.orthogonality_left};row("C02",qe,2);
 double c[]={1,2,2,4,3,6};GO(vmar_nac_svd(M(c,3,2),CFG,MO(u,3,2),VO(s,2),MO(v,2,2),&d,W));row("C03",s,2);double qs[]={d.reconstruction,d.orthogonality_left,d.orthogonality_right,d.residual_left,d.residual_right};row("C04",qs,5);
 GO(vmar_nac_rank(V(s,2),POL,&r));double rk=(double)r.rank;row("C05",&rk,1);GO(vmar_nac_pinv(M(u,3,2),V(s,2),M(v,2,2),POL,MO(x,2,3),W));row("C06",x,6);
 GO(vmar_nac_lstsq(M(u,3,2),V(s,2),M(v,2,2),POL,M(b,3,1),MO(x,2,1),W));row("C07",x,2);
 GO(vmar_nac_project(M(u,3,2),V(s,2),M(v,2,2),POL,VMAR_NA_COL,M(b,3,1),MO(x,3,1),W));row("C08",x,3);
 GO(vmar_nac_basis(M(u,3,2),V(s,2),M(v,2,2),POL,VMAR_NA_RIGHT_NULL,MO(q,2,2),W));for(size_t i=0;i<2;i++)for(size_t j=0;j<2;j++)z[i*2+j]=q[i*2]*q[j*2];row("C09",z,4);
 double w[]={1,1,0,0,0,2},rhs[]={2,4};GO(vmar_nac_svd(M(w,2,3),CFG,MO(u,2,2),VO(s,2),MO(v,2,3),&d,W));GO(vmar_nac_lstsq(M(u,2,2),V(s,2),M(v,2,3),POL,M(rhs,2,1),MO(x,3,1),W));row("C10",x,3);
 double e[]={1,0,0,0,.01,0,0,0,.0001},y[]={1,.01,.0011};GO(vmar_nac_svd(M(e,3,3),CFG,MO(u,3,3),VO(s,3),MO(v,3,3),&d,W));GO(vmar_nac_tikhonov(M(u,3,3),V(s,3),M(v,3,3),.001,M(y,3,1),MO(x,3,1),W));row("C11",x,3);
 double tiny=0x1p-1074,one=1;GO(vmar_nac_tikhonov(M(&one,1,1),V(&tiny,1),M(&one,1,1),tiny,M(&tiny,1,1),MO(x,1,1),W));row("C12",x,1);
 double extreme[]={1e200,0,0,1e-200};GO(vmar_nac_svd(M(extreme,2,2),CFG,MO(u,2,2),VO(s,2),MO(v,2,2),&d,W));double rel[]={s[0]/1e200,s[1]/1e-200};row("C13",rel,2);return 0;}
