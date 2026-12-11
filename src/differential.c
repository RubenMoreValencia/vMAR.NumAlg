#include "linear_internal.h"
#include <vmar_numalg/differential.h>
#include <stdlib.h>
#define RANGE VMAR_NA_ERR_RANGE
#define ZERO VMAR_NA_ERR_ZERO_PIVOT
#define M(a,m,n) ((vmar_na_mat){a,m,n,n,1,(m)*(n)})
#define MO(a,m,n) ((vmar_na_mat_mut){a,m,n,n,1,(m)*(n)})
__attribute__((visibility("hidden"))) vmar_na_status na_qr_unpivoted(vmar_na_mat,vmar_na_mat_mut,vmar_na_vec_mut,vmar_na_perm_mut,vmar_na_work);
__attribute__((visibility("hidden"))) vmar_na_status na_ratio_signed(const na_int*,const na_int*,double*);
static vmar_na_status plan(const int32_t *r,size_t z[5]){
    if(!r||!z)return ARG;
    if(r[1]<1||r[2]<1||r[5]<1)return DIM;
    size_t m=(size_t)r[1],n=(size_t)r[2],k=(size_t)r[5],p=r[3]>0?(size_t)r[3]:0;
    size_t mn,mp,np,planes,work=0,ix=0,tmp=0,q=m<n?m:n;
    if(!mul(m,n,&mn)||!mul(m,p,&mp)||!mul(n,p,&np)||!plus(k,1,&planes))return CAP;
    size_t a=0,b=0,o=0;
    switch(r[0]){
    case VMAR_AD_ADD:case VMAR_AD_SUB:case VMAR_AD_CONJ:case VMAR_AD_DIV:
        if(r[4]<-1||r[4]>1||k!=1||p!=1)return ARG;
        if(r[0]==VMAR_AD_DIV&&(m!=1||n!=1))return DIM;
        if(!mul(mn,2,&a))return CAP;
        b=r[0]==VMAR_AD_CONJ?0:a;o=a;break;
    case VMAR_AD_GEMM:case VMAR_AD_GEMM_BLOCK:
        if(!p)return DIM;
        if(r[0]==VMAR_AD_GEMM&&(k!=1||r[4]<-1||r[4]>1))return ARG;
        if(r[0]==VMAR_AD_GEMM_BLOCK&&r[4]!=0)return ARG;
        if(!mul(mn,planes,&a)||!mul(np,planes,&b)||!mul(mp,planes,&o))return CAP;
        break;
    case VMAR_AD_SOLVE:
        if(m!=n||!p||r[4]!=0)return DIM;
        if(!mul(mn,planes,&a)||!mul(mp,planes,&b))return CAP;
        o=b; CHECK(vmar_nab_workspace_required(m,n,p,&work,&ix));
        /* LU, tangent RHS, staged outputs, historical workspace and permutation. */
        if(!plus(work,mn,&work)||!plus(work,mp,&work)||!plus(ix,n,&ix))return CAP;
        break;
    case VMAR_AD_UNARY:case VMAR_AD_BINARY:
        if(n!=1)return DIM;
        if(r[0]==VMAR_AD_UNARY){if(r[4]<1||r[4]>10)return ARG;if(r[4]==4?(r[3]<-1024||r[3]>1024):r[3]!=1)return ARG;}
        else if(r[4]<1||r[4]>5||p!=1)return ARG;
        if(!mul(m,planes,&a))return CAP;
        o=a;b=r[0]==VMAR_AD_BINARY?a:0;break;
    case VMAR_AD_QR:
        if(k!=1||p!=1||r[4]!=0)return ARG;
        a=mn; if(!mul(m,q,&tmp)||!mul(q,n,&o)||!plus(tmp,o,&o))return CAP;
        CHECK(vmar_nab_workspace_required(m,n,1,&work,&ix));
        if(!plus(work,mn,&work)||!plus(work,q,&work)||!plus(ix,n,&ix))return CAP;
        break;
    default:return ARG;
    }
    if(!plus(work,o,&work))return CAP;
    size_t z0[]={a,b,o,work,ix},bytes;
    for(size_t j=0;j<5;j++)if(!mul(z0[j],j==4?sizeof(size_t):sizeof(double),&bytes))return CAP;
    memcpy(z,z0,sizeof z0);return OK;
}
vmar_na_status vmar_na_ad_layout(const int32_t r[6],size_t z[5]){
    CHECK(env());if(!r||!z)return ARG;span a,b;CHECK(interval(r,6,sizeof *r,&a));CHECK(interval(z,5,sizeof *z,&b));if(overlap(a,b))return ALIAS;return plan(r,z);
}
static vmar_na_status exact2(double a,double b,double c,double d,int sign,double *o){na_int z={0};na_product(&z,a,b,1);if(sign)na_product(&z,c,d,sign);return na_round(&z,o);}
static vmar_na_status quotient(double a,double b,double c,double d,int s,double *x,double *y){
    na_int den={0},re={0},im={0};na_product(&den,c,c,1);if(s)na_product(&den,d,d,-s);
    na_product(&re,a,c,1);if(s)na_product(&re,b,d,-s);na_product(&im,b,c,1);na_product(&im,a,d,-1);
    CHECK(na_ratio_signed(&re,&den,x));return na_ratio_signed(&im,&den,y);
}
/* Stable scaled product of up to three finite factors, avoiding premature
 * overflow/underflow of intermediate products. Not a correctly rounded libm. */
static double product3(double a,double b,double c){int i,j,k;double x=frexp(a,&i),y=frexp(b,&j),z=frexp(c,&k);return ldexp((x*y)*z,i+j+k);}
static vmar_na_status unary_value(int f,int p,double x,double *y){
    switch(f){case 1:*y=exp(x);break;case 2:if(x<=0)return ARG;*y=log(x);break;case 3:if(x<=0)return ARG;*y=sqrt(x);break;
    case 4:if(x==0&&p<0)return ZERO;*y=p==0?1:pow(x,p);break;case 5:*y=sin(x);break;case 6:*y=cos(x);break;case 7:*y=tan(x);break;case 8:*y=tanh(x);break;
    case 9:{double e=exp(-fabs(x));*y=x>=0?1/(1+e):e/(1+e);break;}case 10:*y=-x;break;default:return ARG;}
    return isfinite(*y)?OK:RANGE;
}
/* Compute scaled exp(-u)*v with u>=0: avoids underflow of slope before
 * multiplication by a large tangent. For u>1500 every finite tangent rounds to zero. */
static double exp_tangent(double u,double v,double scale){if(v==0||u>1500)return copysign(0.0,v);int e;double f=frexp(v,&e);double q=floor(u/0.69314718055994530942);double rem=fma(-q,0.69314718055994530942,u);return ldexp((f*scale)*exp(-rem),e-(int)q);}
static vmar_na_status unary_tangent(int f,int p,double x,double y,double v,double *w){
    switch(f){case 1:*w=x<0?exp_tangent(-x,v,1):product3(y,v,1);break;
    case 2:*w=v/x;break;case 3:*w=v/(2*y);break;
    case 4:if(p==0||v==0)*w=0;else if(x==0)*w=p==1?v:0;else { /* scale using integer powers via frexp; exponent range is bounded by 1024. */
        int ex,ev;double fx=frexp(x,&ex),fv=frexp(v,&ev);double g=pow(fx,p-1); /* fx magnitude >= .5; p=-1024 may overflow */
        if(!isfinite(g)||g==0){double logmag=(p-1)*log(fabs(x))+log(fabs(v))+log(fabs((double)p));*w=copysign(exp(logmag),((p<0)^(v<0)^((x<0)&&((p-1)%2!=0)))?-1.0:1.0);}
        else {int eg,ep;g=frexp(g,&eg);double fp=frexp((double)p,&ep);*w=ldexp((g*fv)*fp,(p-1)*ex+ev+eg+ep);}
    }
        break;
    case 5:*w=product3(cos(x),v,1);break;case 6:*w=product3(-sin(x),v,1);break;
    case 7:{double c=cos(x);na_int num={0},den={0};na_product(&num,v,1,1);na_product(&den,c,c,1);return na_ratio_signed(&num,&den,w);}
    case 8:{double e=exp(-2*fabs(x));*w=exp_tangent(2*fabs(x),v,4/((1+e)*(1+e)));break;}
    case 9:{double e=exp(-fabs(x));*w=exp_tangent(fabs(x),v,1/((1+e)*(1+e)));break;}
    case 10:*w=-v;break;default:return ARG;}
    return isfinite(*w)?OK:RANGE;
}
static vmar_na_status execute(const int32_t *r,const double *a,const double *b,double *o,vmar_na_work w,const size_t *z){
    size_t m=(size_t)r[1],n=(size_t)r[2],p=r[3]>0?(size_t)r[3]:0,k=(size_t)r[5],mn=m*n,mp=m*p,np=n*p;int s=r[4];
    switch(r[0]){
    case VMAR_AD_ADD:case VMAR_AD_SUB:
        for(size_t i=0;i<z[2];i++)CHECK(exact2(a[i],1,b[i],1,r[0]==VMAR_AD_ADD?1:-1,o+i));
        break;
    case VMAR_AD_CONJ:for(size_t i=0;i<mn;i++){o[i]=a[i];o[mn+i]=-a[mn+i];}
        break;
    case VMAR_AD_DIV:CHECK(quotient(a[0],a[1],b[0],b[1],s,o,o+1));break;
    case VMAR_AD_GEMM:case VMAR_AD_GEMM_BLOCK:
        for(size_t i=0;i<m;i++)for(size_t j=0;j<p;j++){
            na_int re={0};for(size_t l=0;l<n;l++){na_product(&re,a[i*n+l],b[l*p+j],1);if(r[0]==VMAR_AD_GEMM&&s)na_product(&re,a[mn+i*n+l],b[np+l*p+j],s);}CHECK(na_round(&re,o+i*p+j));
            for(size_t d=1;d<=k;d++){na_int im={0};for(size_t l=0;l<n;l++){na_product(&im,a[i*n+l],b[d*np+l*p+j],1);na_product(&im,a[d*mn+i*n+l],b[l*p+j],1);}CHECK(na_round(&im,o+d*mp+i*p+j));}
        }
        break;
    case VMAR_AD_SOLVE:{
        double *lu=o+z[2],*rhs=lu+mn;size_t *perm=w.index;vmar_na_work sub={{rhs+mp,w.real.capacity-z[2]-mn-mp},perm+n,w.index_capacity-n};
        CHECK(vmar_nab_lu(M(a,m,n),MO(lu,m,n),(vmar_na_perm_mut){perm,n,n},sub));
        vmar_na_perm pp={perm,n,n};CHECK(vmar_nab_lu_solve(M(lu,m,n),pp,M(b,m,p),MO(o,m,p),sub));
        for(size_t d=1;d<=k;d++){
            for(size_t i=0;i<m;i++)for(size_t j=0;j<p;j++){na_int v={0};na_product(&v,b[d*mp+i*p+j],1,1);for(size_t l=0;l<n;l++)na_product(&v,a[d*mn+i*n+l],o[l*p+j],-1);CHECK(na_round(&v,rhs+i*p+j));}
            CHECK(vmar_nab_lu_solve(M(lu,m,n),pp,M(rhs,m,p),MO(o+d*mp,m,p),sub));
        }
        break;}
    case VMAR_AD_UNARY:
        for(size_t i=0;i<m;i++){CHECK(unary_value(s,r[3],a[i],o+i));for(size_t d=1;d<=k;d++)CHECK(unary_tangent(s,r[3],a[i],o[i],a[d*m+i],o+d*m+i));}
        break;
    case VMAR_AD_BINARY:
        for(size_t i=0;i<m;i++){
            double x=a[i],y=b[i];
            if(s==5){if((x==0&&y==0)||(x==0&&y<0))return ARG; o[i]=atan2(x,y);}
            else if(s==4){if(y==0)return ZERO;o[i]=x/y;if(!isfinite(o[i]))return RANGE;}
            else if(s==3)CHECK(exact2(x,y,0,0,0,o+i));else CHECK(exact2(x,1,y,1,s==1?1:-1,o+i));
            for(size_t d=1;d<=k;d++){size_t h=d*m+i;double v=a[h],t=b[h];if(s<=2)CHECK(exact2(v,1,t,1,s==1?1:-1,o+h));else if(s==3)CHECK(exact2(v,y,x,t,1,o+h));else{na_int num={0},den={0};na_product(&num,v,y,1);na_product(&num,x,t,-1);na_product(&den,y,y,1);if(s==5)na_product(&den,x,x,1);CHECK(na_ratio_signed(&num,&den,o+h));}}
        }
        break;
    case VMAR_AD_QR:{size_t q=m<n?m:n;double *qr=o+z[2],*tau=qr+mn;size_t *perm=w.index;vmar_na_work sub={{tau+q,w.real.capacity-z[2]-mn-q},perm+n,w.index_capacity-n};
        CHECK(na_qr_unpivoted(M(a,m,n),MO(qr,m,n),(vmar_na_vec_mut){tau,q,1,q},(vmar_na_perm_mut){perm,n,n},sub));
        CHECK(vmar_nab_qr_form_q(M(qr,m,n),(vmar_na_vec){tau,q,1,q},MO(o,m,q),sub));
        double *rr=o+m*q;for(size_t i=0;i<q;i++){double sign=qr[i*n+i]<0?-1:1;for(size_t j=0;j<m;j++)o[j*q+i]*=sign;for(size_t j=0;j<n;j++)rr[i*n+j]=j<i?0:sign*qr[i*n+j];}
        break;}
    default:return ARG;}
    return OK;
}
vmar_na_status vmar_na_ad_run(const int32_t r[6],const double *a,size_t ac,const double *b,size_t bc,double *out,size_t oc,vmar_na_work w){
    CHECK(env());size_t z[5];CHECK(plan(r,z));if(!a||!out||(z[1]&&!b))return ARG;
    if(ac<z[0]||bc<z[1]||oc<z[2])return CAP;
    if(!w.real.data||w.real.capacity<z[3]||(z[4]&&(!w.index||w.index_capacity<z[4])))return WS;
    if((bc&&!b)||(w.index_capacity&&!w.index))return ARG;
    span inputs[3],o,wr,wi;CHECK(interval(r,6,sizeof *r,inputs));CHECK(interval(a,ac,sizeof(double),inputs+1));CHECK(interval(b,bc,sizeof(double),inputs+2));CHECK(interval(out,oc,sizeof(double),&o));CHECK(interval(w.real.data,w.real.capacity,sizeof(double),&wr));CHECK(interval(w.index,w.index_capacity,sizeof(size_t),&wi));
    if(overlap(o,wr)||overlap(o,wi)||overlap(wr,wi))return ALIAS;
    for(size_t i=0;i<3;i++)if(overlap(o,inputs[i])||overlap(wr,inputs[i])||overlap(wi,inputs[i]))return ALIAS;
    for(size_t i=0;i<z[0];i++)if(!isfinite(a[i]))return NF;
    for(size_t i=0;i<z[1];i++)if(!isfinite(b[i]))return NF;
    CHECK(execute(r,a,b,w.real.data,w,z));memcpy(out,w.real.data,z[2]*sizeof(double));return OK;
}
#define LIMIT ((size_t)268435456)
static int32_t ffi_plan(const int32_t *r,size_t z[5],size_t *bytes){
    vmar_na_status st=vmar_na_ad_layout(r,z);if(st)return st;size_t total=0,v;
    for(size_t i=0;i<5;i++){if(i<3&&z[i]>INT32_MAX)return 16;if(!mul(z[i],i==4?sizeof(size_t):8,&v)||!plus(total,v,&total)||total>LIMIT)return 16;}
    *bytes=total;return 0;
}
void vmar_na_ad_ffi_abi(int32_t *abi){if(abi)*abi=10000;}
void vmar_na_ad_ffi_layout(const int32_t r[6],int32_t sizes[3],double resources[3],int32_t *status){
    if(!status)return;
    size_t z[5],bytes;*status=(!sizes||!resources)?ARG:ffi_plan(r,z,&bytes);if(*status)return;
    span a,b,c;*status=interval(r,6,sizeof *r,&a);if(*status)return;*status=interval(sizes,3,sizeof *sizes,&b);if(*status)return;*status=interval(resources,3,sizeof *resources,&c);if(*status)return;if(overlap(a,b)||overlap(a,c)||overlap(b,c)){*status=ALIAS;return;}
    for(size_t i=0;i<3;i++)sizes[i]=(int32_t)z[i];
    resources[0]=(double)z[3];resources[1]=(double)z[4];resources[2]=(double)bytes;
}
void vmar_na_ad_ffi_run(const int32_t r[6],const int32_t sizes[3],const double *a,const double *b,double *o,int32_t *status){
    if(!status)return;
    size_t z[5],bytes;*status=ffi_plan(r,z,&bytes);if(*status)return;if(!sizes||!o||!a||(z[1]&&!b)){*status=ARG;return;}for(size_t i=0;i<3;i++)if(sizes[i]!=(int32_t)z[i]){*status=CAP;return;}
    span ss,os;*status=interval(sizes,3,sizeof *sizes,&ss);if(*status)return;*status=interval(o,z[2],sizeof *o,&os);if(*status)return;if(overlap(ss,os)){*status=ALIAS;return;}
    double *work=malloc(z[3]*sizeof(double));size_t *ix=z[4]?malloc(z[4]*sizeof(size_t)):NULL;if(!work||(z[4]&&!ix)){*status=15;}else *status=vmar_na_ad_run(r,a,z[0],b,z[1],o,z[2],(vmar_na_work){{work,z[3]},ix,z[4]});free(work);free(ix);
}
