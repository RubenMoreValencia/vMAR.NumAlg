#include "b_common.h"
static uint32_t rng=UINT32_C(20261207);
static double small(void){rng=rng*UINT32_C(1664525)+UINT32_C(1013904223);return ((double)(rng%17)-8)/8;}
int main(void){char id[40];double a[100],f[100],l[100],q[100],tau[10],x[20],b[20],z[20];size_t p[10];for(size_t h=0;h<20;h++){size_t n=2+h%7;double tol=100*n*0x1p-53;for(size_t i=0;i<n;i++)for(size_t j=0;j<n;j++)a[i*n+j]=i==j?n+1:small();for(size_t i=0;i<2*n;i++)x[i]=small();multiply(a,x,b,n,n,2);int s=vmar_nab_lu(M(a,n,n),MO(f,n,n),PO(p,n),BW);snprintf(id,sizeof id,"BL%02zu reconstruction",h);TEST(id,s==OK&&luerr(a,f,p,n)<=tol);snprintf(id,sizeof id,"BL%02zu multi-RHS",h);TEST(id,s==OK&&vmar_nab_lu_solve(M(f,n,n),P(p,n),M(b,n,2),MO(z,n,2),BW)==OK&&nearv(z,x,2*n,tol));
 for(size_t i=0;i<n;i++)for(size_t j=0;j<n;j++)l[i*n+j]=i==j?2+j/4.0:i>j?small():0;
 for(size_t i=0;i<n;i++)for(size_t j=0;j<n;j++){a[i*n+j]=0;for(size_t k=0;k<n;k++)a[i*n+j]+=l[i*n+k]*l[j*n+k];}
 multiply(a,x,b,n,n,2);s=vmar_nab_cholesky(M(a,n,n),MO(f,n,n),BW);snprintf(id,sizeof id,"BCG%02zu reconstruction",h);TEST(id,s==OK&&cholerr(a,f,n)<=tol);snprintf(id,sizeof id,"BCG%02zu multi-RHS",h);TEST(id,s==OK&&vmar_nab_cholesky_solve(M(f,n,n),M(b,n,2),MO(z,n,2),BW)==OK&&nearv(z,x,2*n,tol));
 size_t m=n+2,k=n;if(h%2){m=n;n=k+2;}else n=k;tol=100*fmax(m,n)*0x1p-53;for(size_t i=0;i<m;i++)for(size_t j=0;j<n;j++)a[i*n+j]=i==j?k+1:small();s=vmar_nab_qrcp(M(a,m,n),MO(f,m,n),VO(tau,k),PO(p,n),BW);if(s==OK)s=vmar_nab_qr_form_q(M(f,m,n),V(tau,k),MO(q,m,k),BW);snprintf(id,sizeof id,"BQG%02zu reconstruction",h);TEST(id,s==OK&&qrerr(a,f,q,p,m,n)<=tol);snprintf(id,sizeof id,"BQG%02zu orthogonality",h);TEST(id,s==OK&&orth(q,m,k)<=tol);}
 /* A non-diagonal Householder with tiny input values must still create an orthogonal Q. */
 double tiny[]={DBL_TRUE_MIN,DBL_TRUE_MIN};int s=vmar_nab_qrcp(M(tiny,2,1),MO(f,2,1),VO(tau,1),PO(p,1),BW);if(s==OK)s=vmar_nab_qr_form_q(M(f,2,1),V(tau,1),MO(q,2,1),BW);TEST("B-QR tiny reflector",s==OK&&orth(q,2,1)<=1e-14&&near(fabs(q[0]),sqrt(.5),1e-14)&&near(fabs(q[1]),sqrt(.5),1e-14));
 double t=DBL_TRUE_MIN,rc;size_t pp=0;TEST("B-rcond minimum scale",vmar_nab_lu_rcond_inf(M(&t,1,1),M(&t,1,1),P(&pp,1),&rc,BW)==OK&&rc==1);
 return finish();}
