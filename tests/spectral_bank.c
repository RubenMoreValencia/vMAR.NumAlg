#include "test_common.h"
/* Independent C-side invariant checks on known spectra built from Givens
   rotations; no reliance on the quality fields as the sole acceptance. */
#define DIMMAX 12
static double real[20000];static size_t indexbuf[1024];
#define CW ((vmar_na_work){{real,20000},indexbuf,1024})
#define CFG ((vmar_na_spectral_config){8*0x1p-53,100})
static uint32_t state=UINT32_C(20261207);
static uint32_t next(void){state=state*UINT32_C(1664525)+UINT32_C(1013904223);return state;}
static void ortho(double *a,size_t n){memset(a,0,n*n*sizeof(double));for(size_t i=0;i<n;i++)a[i*n+i]=1;for(size_t j=0;j<3*n;j++){size_t p=next()%n,q=next()%n;if(p==q)q=(q+1)%n;double c=next()%2?.6:5./13,s=next()%2?sqrt(1-c*c):-sqrt(1-c*c);for(size_t i=0;i<n;i++){double x=a[i*n+p],y=a[i*n+q];a[i*n+p]=c*x-s*y;a[i*n+q]=s*x+c*y;}}}
static double norm(const double *a,size_t n){double s=0;for(size_t i=0;i<n;i++)s+=a[i]*a[i];return sqrt(s);}
static double orthleft(const double *a,size_t m,size_t k){double z=0;for(size_t i=0;i<k;i++)for(size_t j=0;j<k;j++){double v=-(i==j);for(size_t l=0;l<m;l++)v+=a[l*k+i]*a[l*k+j];z+=v*v;}return sqrt(z);}
static double orthright(const double *a,size_t k,size_t n){double z=0;for(size_t i=0;i<k;i++)for(size_t j=0;j<k;j++){double v=-(i==j);for(size_t l=0;l<n;l++)v+=a[i*n+l]*a[j*n+l];z+=v*v;}return sqrt(z);}
int main(void){double a[DIMMAX*DIMMAX],q[DIMMAX*DIMMAX],r[DIMMAX*DIMMAX],u[DIMMAX*DIMMAX],v[DIMMAX*DIMMAX],s[DIMMAX],expected[DIMMAX],err[DIMMAX];vmar_na_spectral_quality quality;char id[64];
    const size_t shapes[][2]={{2,2},{5,3},{3,5},{8,8},{12,6},{6,12}};
    for(size_t shape=0;shape<6;shape++)for(size_t mode=0;mode<5;mode++){
        size_t m=shapes[shape][0],n=shapes[shape][1],k=m<n?m:n;double tol=100*(m>n?m:n)*0x1p-53;
        ortho(q,m);ortho(r,n);for(size_t j=0;j<k;j++){expected[j]=mode==0?(double)(k-j):mode==1?(j<k/2?2.:1.):mode==2?(j<k/2?2.:0.):mode==3?(j<k-1?1.:1e-8):0.;}
        for(size_t i=0;i<m;i++)for(size_t j=0;j<n;j++){double z=0;for(size_t h=0;h<k;h++)z+=q[i*m+h]*expected[h]*r[j*n+h];a[i*n+j]=z;}
        vmar_na_status st=vmar_nac_svd(M(a,m,n),CFG,MO(u,m,k),VO(s,k),MO(v,k,n),&quality,CW);
        snprintf(id,sizeof id,"SB%zux%zu-%zu-status",m,n,mode);TEST(id,st==VMAR_NA_OK);if(st!=VMAR_NA_OK)return finish();
        for(size_t j=0;j<k;j++)err[j]=s[j]-expected[j];
        snprintf(id,sizeof id,"SB%zux%zu-%zu-spectrum",m,n,mode);TEST(id,norm(err,k)<=tol*fmax(norm(expected,k),1));
        double rec=0,rl=0,rr=0,scale=fmax(norm(a,m*n),1);for(size_t i=0;i<m;i++)for(size_t j=0;j<n;j++){double z=-a[i*n+j];for(size_t h=0;h<k;h++)z+=u[i*k+h]*s[h]*v[h*n+j];rec+=z*z;}
        for(size_t i=0;i<m;i++)for(size_t h=0;h<k;h++){double z=-u[i*k+h]*s[h];for(size_t j=0;j<n;j++)z+=a[i*n+j]*v[h*n+j];rl+=z*z;}
        for(size_t j=0;j<n;j++)for(size_t h=0;h<k;h++){double z=-v[h*n+j]*s[h];for(size_t i=0;i<m;i++)z+=a[i*n+j]*u[i*k+h];rr+=z*z;}
        snprintf(id,sizeof id,"SB%zux%zu-%zu-reconstruction",m,n,mode);TEST(id,sqrt(rec)/scale<=tol);
        snprintf(id,sizeof id,"SB%zux%zu-%zu-orthogonal",m,n,mode);TEST(id,orthleft(u,m,k)<=tol&&orthright(v,k,n)<=tol);
        snprintf(id,sizeof id,"SB%zux%zu-%zu-residuals",m,n,mode);TEST(id,sqrt(rl)/scale<=tol&&sqrt(rr)/scale<=tol);
        vmar_na_rank_info rank;size_t ex=0;for(size_t j=0;j<k;j++)if(expected[j]>1e-10)ex++;snprintf(id,sizeof id,"SB%zux%zu-%zu-rank",m,n,mode);TEST(id,vmar_nac_rank(V(s,k),((vmar_na_rank_policy){1e-10,0}),&rank)==VMAR_NA_OK&&rank.rank==ex);
    }
    for(size_t n=2;n<=12;n+=2)for(size_t mode=0;mode<2;mode++){
        double tol=100*n*0x1p-53;ortho(q,n);for(size_t i=0;i<n;i++)expected[i]=mode?(i<n/2?-1.:2.):(double)i-(double)n/2;
        for(size_t i=0;i<n;i++)for(size_t j=i;j<n;j++){double z=0;for(size_t h=0;h<n;h++)z+=q[i*n+h]*expected[h]*q[j*n+h];a[i*n+j]=a[j*n+i]=z;}
        vmar_na_status st=vmar_nac_eigh(M(a,n,n),CFG,VO(s,n),MO(u,n,n),&quality,CW);snprintf(id,sizeof id,"EB%zu-%zu-status",n,mode);TEST(id,st==VMAR_NA_OK);if(st!=VMAR_NA_OK)return finish();for(size_t j=0;j<n;j++)err[j]=s[j]-expected[j];snprintf(id,sizeof id,"EB%zu-%zu-spectrum",n,mode);TEST(id,norm(err,n)<=tol*fmax(norm(expected,n),1));
        double z=0;for(size_t i=0;i<n;i++)for(size_t j=0;j<n;j++){double v0=-u[i*n+j]*s[j];for(size_t h=0;h<n;h++)v0+=a[i*n+h]*u[h*n+j];z+=v0*v0;}
        snprintf(id,sizeof id,"EB%zu-%zu-residual",n,mode);TEST(id,sqrt(z)/fmax(norm(a,n*n),1)<=tol);snprintf(id,sizeof id,"EB%zu-%zu-orthogonal",n,mode);TEST(id,orthleft(u,n,n)<=tol);
    }
    double one=1,tiny=DBL_TRUE_MIN,big=DBL_MAX,out=77;TEST("CE-lstsq-tiny-reciprocal",vmar_nac_lstsq(M(&one,1,1),V(&tiny,1),M(&one,1,1),((vmar_na_rank_policy){0,0}),M(&tiny,1,1),MO(&out,1,1),CW)==VMAR_NA_OK&&out==1);
    TEST("CE-tikhonov-max",vmar_nac_tikhonov(M(&one,1,1),V(&big,1),M(&one,1,1),big,M(&big,1,1),MO(&out,1,1),CW)==VMAR_NA_OK&&out==.5);
    return finish();
}
