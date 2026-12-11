/* NA-H01..04. Dense real matrices, caller-owned arena, transactional output. */
#include "linear_internal.h"
#include <vmar_numalg/dynamics.h>
#include <stdlib.h>
#include <complex.h>
#define NUM VMAR_NA_ERR_NUMERICAL
#define RANGE VMAR_NA_ERR_RANGE
#define NC VMAR_NA_ERR_NO_CONVERGENCE
#define EPS DBL_EPSILON
#define LOOP(i,n) for(size_t i=0;i<(n);++i)
typedef vmar_na_status code;
typedef struct {double *p; size_t *ix; size_t budget; double *diag;} arena;
static double *take(arena *s,size_t n){double *p=s->p;s->p+=n;return p;}
static void copyd(double *y,const double *x,size_t n){memcpy(y,x,n*sizeof *y);}
static bool finite_all(const double *x,size_t n){
    LOOP(i,n) if(!isfinite(x[i]))return false;
    return true;
}
static double fn(const double *x,size_t n){
    double z=0;
    LOOP(i,n) z=hypot(z,x[i]);
    return z;
}
static void eye(double *a,size_t n){
    memset(a,0,n*n*sizeof *a);
    LOOP(i,n)a[i*n+i]=1;
}
static void tr(const double *a,double *b,size_t n,size_t m){
    LOOP(i,n)LOOP(j,m)b[j*n+i]=a[i*m+j];
}
static void sym(double *a,size_t n){
    LOOP(i,n)LOOP(j,i)a[i*n+j]=a[j*n+i]=.5*a[i*n+j]+.5*a[j*n+i];
}
static void product(const double *a,const double *b,double *c,size_t n,size_t k,size_t m){
    LOOP(i,n)LOOP(j,m){
        long double v=0;
        LOOP(h,k)v+=(long double)a[i*k+h]*b[h*m+j];
        c[i*m+j]=(double)v;
    }
}
/* Reuse the historical multi-RHS factorization with its own workspace. */
static code solve(const double *a,const double *b,double *x,size_t n,size_t m,arena s){
    size_t d,l;
    CHECK(vmar_nab_workspace_required(n,n,m,&d,&l));
    double *lu=take(&s,n*n);
    vmar_na_work w={{s.p,d},s.ix+n,l};
    vmar_na_mat_mut f={lu,n,n,n,1,n*n};
    CHECK(vmar_nab_lu((vmar_na_mat){a,n,n,n,1,n*n},f,(vmar_na_perm_mut){s.ix,n,n},w));
    return vmar_nab_lu_solve((vmar_na_mat){lu,n,n,n,1,n*n},(vmar_na_perm){s.ix,n,n},
        (vmar_na_mat){b,n,m,m,1,n*m},(vmar_na_mat_mut){x,n,m,m,1,n*m},w);
}
/* Orthogonal similarity by a Householder reflector on [k,k+r). */
static void reflect(double *h,double *q,size_t n,size_t k,size_t r,double *v){
    double norm=fn(v,r);
    if(!norm)return;
    LOOP(i,r)v[i]/=norm;
    v[0]+=copysign(1.,v[0]);
    norm=fn(v,r);
    LOOP(i,r)v[i]/=norm;
    LOOP(j,n){
        double t=0;
        LOOP(i,r)t+=v[i]*h[(k+i)*n+j];
        LOOP(i,r)h[(k+i)*n+j]-=2*v[i]*t;
    }
    LOOP(j,n){
        double t=0,u=0;
        LOOP(i,r){t+=v[i]*h[j*n+k+i];u+=v[i]*q[j*n+k+i];}
        LOOP(i,r){h[j*n+k+i]-=2*v[i]*t;q[j*n+k+i]-=2*v[i]*u;}
    }
}
static code schur(const double *a,double *q,double *h,double *wr,double *wi,size_t n,arena s){
    double *v=s.p;
    double scale=0;
    LOOP(i,n*n)scale=fmax(scale,fabs(a[i]));
    int power=scale?ilogb(scale):0;
    LOOP(i,n*n){
        h[i]=scalbn(a[i],-power);
        if(a[i] && !h[i])return RANGE;
    }
    eye(q,n);
    for(size_t j=0;j+2<n;j++){
        LOOP(i,n-j-1)v[i]=h[(i+j+1)*n+j];
        reflect(h,q,n,j+1,n-j-1,v);
        for(size_t i=j+2;i<n;i++)h[i*n+j]=0;
    }
    size_t end=n,it=0,age=0;
    while(end){
        size_t b=end-1,l=b;
        while(l){
            double left=h[(l-1)*n+l-1],right=h[l*n+l];
            double sub=fabs(h[l*n+l-1]),sup=fabs(h[(l-1)*n+l]);
            if(sub==0 || (sub<=8*EPS*(fabs(left)+fabs(right)) &&
              (long double)sub*sup<=8*EPS*(long double)fmax(fabs(left),fabs(right))*fmax(fabs(left-right),sub))){
                h[l*n+l-1]=0;break;
            }
            --l;
        }
        if(l==b){wr[b]=h[b*n+b];wi[b]=0;--end;age=0;continue;}
        size_t p=b-1;
        double x=h[p*n+p],y=h[p*n+b],z=h[b*n+p],w=h[b*n+b];
        double mid=(x+w)*.5,delta=(x-w)*.5;
        long double disc=(long double)delta*delta+(long double)y*z;
        if(l==p && disc<0){
            wr[p]=wr[b]=mid;wi[p]=(double)sqrtl(-disc);wi[b]=-wi[p];
            end-=2;age=0;continue;
        }
        if(it++>=s.budget)return NC;
        bool single=disc>=0 || (++age%24==0);
        double shift=mid-copysign((double)sqrtl(fabsl(disc)),delta);
        if(disc<0 && single)shift=w+.75*fabs(z);
        /* Francis bulge chase. The first column of the shift polynomial
           is formed only once. Subsequent reflectors remove the bulge. */
        for(size_t k=l;k<b;k++){
            size_t r=single||k+2>b?2:3;
            if(k>l){
                LOOP(j,r)v[j]=h[(k+j)*n+k-1];
            }else{
                double u=h[k*n+k],t=h[(k+1)*n+k];
                if(single){v[0]=u-shift;v[1]=t;}
                else{
                    v[0]=(u-x)*(u-w)-y*z+h[k*n+k+1]*t;
                    v[1]=t*(u+h[(k+1)*n+k+1]-x-w);
                    v[2]=t*h[(k+2)*n+k+1];
                }
            }
            reflect(h,q,n,k,r,v);
            if(k>l)for(size_t j=1;j<r;j++)h[(k+j)*n+k-1]=0;
        }
    }
    LOOP(i,n*n)h[i]=scalbn(h[i],power);
    LOOP(i,n){wr[i]=scalbn(wr[i],power);wi[i]=scalbn(wi[i],power);}
    s.diag[0]+=it;
    return finite_all(h,n*n)&&finite_all(wr,n)&&finite_all(wi,n)?OK:RANGE;
}
static code exponential(const double *a,double *out,size_t n,arena s){
    static const double b[]={64764752532480000.,32382376266240000.,7771770303897600.,
      1187353796428800.,129060195264000.,10559470521600.,670442572800.,33522128640.,
      1323241920.,40840800.,960960.,16380.,182.,1.};
    size_t d=n*n;
    double *x=take(&s,d),*p=take(&s,d),*u=take(&s,d),*v=take(&s,d);
    double *tmp=take(&s,d),*den=take(&s,d),*num=take(&s,d);
    long double norm=0;
    LOOP(j,n){
        long double col=0;
        LOOP(i,n)col+=fabs(a[i*n+j]);
        norm=fmaxl(norm,col);
    }
    if(!isfinite(norm))return RANGE;
    int count=0;
    while(norm>5.371920351148152L){count++;norm*=.5L;}
    s.diag[1]=count;
    LOOP(i,d)x[i]=scalbn(a[i],-count);
    product(x,x,p,n,n,n);
    LOOP(k,2){
        double *r=k?u:v;
        eye(r,n);
        LOOP(i,d)r[i]*=b[12+k];
        for(int j=10;j>=0;j-=2){
            product(r,p,tmp,n,n,n);
            copyd(r,tmp,d);
            LOOP(i,n)r[i*n+i]+=b[j+k];
        }
    }
    product(x,u,tmp,n,n,n);
    LOOP(i,d){den[i]=v[i]-tmp[i];num[i]=v[i]+tmp[i];}
    CHECK(solve(den,num,out,n,n,s));
    product(den,out,tmp,n,n,n);
    LOOP(i,d)tmp[i]-=num[i];
    s.diag[2]=fn(tmp,d)/(fn(den,d)*fn(out,d)+fn(num,d));
    for(int j=0;j<count;j++){
        product(out,out,tmp,n,n,n);
        if(!finite_all(tmp,d))return RANGE;
        copyd(out,tmp,d);
    }
    return OK;
}
/* Complete pivoting for Schur block pairs of order at most four. */
static code local_solve(double a[4][5],size_t n,double *x,double scale,double *ratio){
    size_t idx[]={0,1,2,3};
    LOOP(k,n){
        size_t r=k,c=k;
        for(size_t i=k;i<n;i++)for(size_t j=k;j<n;j++)
            if(fabs(a[i][j])>fabs(a[r][c])){r=i;c=j;}
        double pivot=fabs(a[r][c]);
        if(!pivot || pivot<=4*EPS*scale)return NUM;
        *ratio=fmin(*ratio,pivot/scale);
        LOOP(j,n+1){double t=a[k][j];a[k][j]=a[r][j];a[r][j]=t;}
        LOOP(i,n){double t=a[i][k];a[i][k]=a[i][c];a[i][c]=t;}
        size_t t=idx[k];idx[k]=idx[c];idx[c]=t;
        for(size_t i=k+1;i<n;i++){
            double f=a[i][k]/a[k][k];
            for(size_t j=k+1;j<=n;j++)a[i][j]-=f*a[k][j];
        }
    }
    for(size_t i=n;i-->0;){
        double t=a[i][n];
        for(size_t j=i+1;j<n;j++)t-=a[i][j]*x[idx[j]];
        x[idx[i]]=t/a[i][i];
    }
    return finite_all(x,n)?OK:RANGE;
}
/* Schur of A and B^T. Both triangular factors act from high to low indices. */
static code syl(const double *a,double *x,size_t n,size_t m,bool disc,bool ly,arena s){
    size_t d=n*n,e=m*m,f=n*m;
    const double *b=a+d,*c=ly?b:b+e;
    double *q=take(&s,d),*t=take(&s,d),*p=take(&s,e),*u=take(&s,e);
    double *bt=take(&s,e),*qt=take(&s,d),*tmp=take(&s,f),*y=take(&s,f);
    double *wr=take(&s,n+m),*wi=take(&s,n+m);
    CHECK(schur(a,q,t,wr,wi,n,s));
    if(ly){
        LOOP(i,n)LOOP(j,i)if(c[i*n+j]!=c[j*n+i])return VMAR_NA_ERR_NOT_SYMMETRIC;
        copyd(p,q,d);copyd(u,t,d);copyd(bt,a,d);
    }else{
        tr(b,bt,m,m);
        CHECK(schur(bt,p,u,wr,wi,m,s));
    }
    tr(q,qt,n,n);
    product(qt,c,tmp,n,n,m);product(tmp,p,y,n,m,m);
    if(ly&&!disc)LOOP(i,f)y[i]=-y[i];
    s.diag[4]=1;
    for(size_t hi=n;hi;){
        size_t r=hi>1&&t[(hi-1)*n+hi-2]?2:1,lo=hi-r;
        /* Previously solved rows contribute T12 Y2 (U^T in discrete time). */
        LOOP(i,r)LOOP(j,m){
            long double sum=0;
            for(size_t k=hi;k<n;k++)sum+=(long double)t[(lo+i)*n+k]*y[k*m+j];
            tmp[i*m+j]=(double)sum;
        }
        LOOP(i,r)LOOP(j,m){
            if(disc){
                long double z=0;
                LOOP(k,m)z+=(long double)tmp[i*m+k]*u[j*m+k];
                y[(lo+i)*m+j]+=(double)z;
            }else y[(lo+i)*m+j]-=tmp[i*m+j];
        }
        for(size_t right=m;right;){
            size_t h=right>1&&u[(right-1)*m+right-2]?2:1,left=right-h;
            double mat[4][5]={{0}},sol[4]={0},scale=0;
            LOOP(i,r)LOOP(j,h){
                size_t row=i*h+j;
                double rhs=y[(lo+i)*m+left+j];
                LOOP(k,r){
                    double v=t[(lo+i)*n+lo+k];
                    for(size_t l=right;l<m;l++)
                        rhs+=(disc?v:-(double)(i==k))*y[(lo+k)*m+l]*u[(left+j)*m+l];
                    LOOP(l,h){
                        double z=u[(left+j)*m+left+l];
                        mat[row][k*h+l]=disc?(double)(i==k&&j==l)-v*z:v*(j==l)+z*(i==k);
                        scale=fmax(scale,disc?1+fabs(v*z):fabs(v)+fabs(z));
                    }
                }
                mat[row][r*h]=rhs;
            }
            CHECK(local_solve(mat,r*h,sol,scale,s.diag+4));
            LOOP(i,r)LOOP(j,h)y[(lo+i)*m+left+j]=sol[i*h+j];
            right=left;
        }
        hi=lo;
    }
    tr(p,bt,m,m);product(q,y,tmp,n,n,m);product(tmp,bt,x,n,m,m);
    if(ly)sym(x,n);
    if(ly)tr(a,bt,n,n);else copyd(bt,b,e);
    product(a,x,tmp,n,n,m);
    if(disc)product(tmp,bt,y,n,m,m);else product(x,bt,y,n,m,m);
    LOOP(i,f)y[i]=disc?x[i]-y[i]-c[i]:tmp[i]+y[i]+(ly?c[i]:-c[i]);
    double an=fn(a,d),bn=fn(bt,e),den=(disc?1+an*bn:an+bn)*fn(x,f)+fn(c,f);
    if(!isfinite(den))return RANGE;
    s.diag[2]=fn(y,f)/(den?den:1);
    return s.diag[2]<=1e-9?OK:NUM;
}
/* Symmetric pivoted Schur complements. Numerical semidefiniteness uses
   a norm-relative cutoff. R is required to be strictly positive. */
static code positive(const double *a,size_t n,bool strict,arena s){
    double *z=s.p;
    copyd(z,a,n*n);
    LOOP(i,n)LOOP(j,i)if(a[i*n+j]!=a[j*n+i])return VMAR_NA_ERR_NOT_SYMMETRIC;
    double tol=64*EPS*n*fn(a,n*n);
    if(!isfinite(tol))return RANGE;
    LOOP(k,n){
        size_t p=k;
        for(size_t i=k+1;i<n;i++)if(z[i*n+i]>z[p*n+p])p=i;
        if(z[p*n+p]<=tol){
            if(strict)return VMAR_NA_ERR_NOT_POSDEF;
            for(size_t i=k;i<n;i++)for(size_t j=k;j<n;j++)
                if(fabs(z[i*n+j])>tol)return VMAR_NA_ERR_NOT_POSDEF;
            return OK;
        }
        LOOP(i,n){double t=z[i*n+k];z[i*n+k]=z[i*n+p];z[i*n+p]=t;}
        LOOP(j,n){double t=z[k*n+j];z[k*n+j]=z[p*n+j];z[p*n+j]=t;}
        for(size_t i=k+1;i<n;i++)for(size_t j=k+1;j<n;j++)
            z[i*n+j]-=(z[i*n+k]/z[k*n+k])*z[k*n+j];
    }
    return OK;
}
/* PBH rank of [A-lambda I,B] or [A^T-lambda I,Q]. Split complex
   arithmetic keeps the double arena free of incompatible pointer casts. */
static code pbh(const double *a,const double *b,size_t n,size_t m,
                bool dual,double re,double im,arena s){
    size_t c=n+m;
    double *x=take(&s,n*c),*y=s.p;
    double scale=0;
    LOOP(i,n)LOOP(j,c){
        x[i*c+j]=j<n?a[dual?j*n+i:i*n+j]-(i==j?re:0):b[i*m+j-n];
        y[i*c+j]=i==j?-im:0;
        scale=fmax(scale,hypot(x[i*c+j],y[i*c+j]));
    }
    size_t r=0;
    for(size_t k=0;k<c && r<n;k++){
        size_t p=r;
        for(size_t i=r+1;i<n;i++)
            if(hypot(x[i*c+k],y[i*c+k])>hypot(x[p*c+k],y[p*c+k]))p=i;
        if(hypot(x[p*c+k],y[p*c+k])<=128*EPS*c*scale)continue;
        for(size_t j=k;j<c;j++){
            double t=x[r*c+j];x[r*c+j]=x[p*c+j];x[p*c+j]=t;
            t=y[r*c+j];y[r*c+j]=y[p*c+j];y[p*c+j]=t;
        }
        for(size_t i=r+1;i<n;i++){
            double complex f=(x[i*c+k]+I*y[i*c+k])/(x[r*c+k]+I*y[r*c+k]);
            for(size_t j=k+1;j<c;j++){
                double complex t=f*(x[r*c+j]+I*y[r*c+j]);
                x[i*c+j]-=creal(t);y[i*c+j]-=cimag(t);
            }
        }
        ++r;
    }
    return r==n?OK:NUM;
}
static code spectrum_check(const double *a,const double *b,const double *q,
                           size_t n,size_t m,bool disc,bool closed,arena s){
    double *v=take(&s,n*n),*t=take(&s,n*n),*re=take(&s,n),*im=take(&s,n);
    CHECK(schur(a,v,t,re,im,n,s));
    double margin=DBL_MAX,guard=128*EPS*n*fmax(1,fn(a,n*n));
    LOOP(i,n){
        double gap=disc?1-hypot(re[i],im[i]):-re[i];
        margin=fmin(margin,gap);
        if(gap<=guard){
            if(closed)return NUM;
            CHECK(pbh(a,b,n,m,false,re[i],im[i],s));
            CHECK(pbh(a,q,n,n,true,re[i],im[i],s));
        }
    }
    if(closed)s.diag[5]=margin;
    return OK;
}
/* Cayley initialization for the continuous problem. All right-hand sides
   are solved directly, including the shifted transition. */
static code cayley(double *a,double *g,double *h,size_t n,arena s){
    size_t d=n*n;
    double *z=take(&s,d),*zt=take(&s,d),*t=take(&s,d),*w=take(&s,d);
    double *l=take(&s,d),*r=take(&s,d),*v=take(&s,d);
    double gamma=fmax(1,fn(a,d))*1.25;
    copyd(z,a,d);
    LOOP(i,n)z[i*n+i]-=gamma;
    tr(z,zt,n,n);
    CHECK(solve(zt,h,t,n,n,s));
    product(g,t,v,n,n,n);
    LOOP(i,d)w[i]=z[i]+v[i];
    copyd(v,w,d);
    LOOP(i,n)v[i*n+i]+=2*gamma;
    CHECK(solve(w,v,a,n,n,s));
    CHECK(solve(z,g,l,n,n,s));
    tr(l,r,n,n);
    CHECK(solve(w,r,g,n,n,s));
    tr(t,r,n,n);tr(w,l,n,n);
    CHECK(solve(l,r,h,n,n,s));
    LOOP(i,d){g[i]*=2*gamma;h[i]*=2*gamma;}
    sym(g,n);sym(h,n);
    return OK;
}
static code doubling(double *a,double *g,double *h,size_t n,arena s){
    size_t d=n*n;
    double *w=take(&s,d),*t=take(&s,d),*l=take(&s,d),*at=take(&s,d);
    double *da=take(&s,d),*dg=take(&s,d),*dh=take(&s,d);
    LOOP(iter,s.budget){
        product(g,h,w,n,n,n);
        LOOP(i,n)w[i*n+i]+=1;
        tr(a,at,n,n);
        CHECK(solve(w,a,l,n,n,s));
        product(a,l,da,n,n,n);
        product(h,l,t,n,n,n);product(at,t,dh,n,n,n);
        CHECK(solve(w,g,l,n,n,s));
        product(a,l,t,n,n,n);product(t,at,dg,n,n,n);
        LOOP(i,d){g[i]+=dg[i];h[i]+=dh[i];}
        sym(g,n);sym(h,n);copyd(a,da,d);
        if(!finite_all(g,d)||!finite_all(h,d)||!finite_all(a,d))return RANGE;
        s.diag[0]++;
        if(fn(dh,d)<=32*EPS*fn(h,d) && fn(a,d)<.5)return OK;
    }
    return NC;
}
static code riccati(const double *a,double *x,size_t n,size_t m,bool disc,arena s){
    size_t d=n*n,f=n*m,e=m*m;
    const double *b=a+d,*q=b+f,*r=q+d;
    double *gain=x+d,*bt=take(&s,f),*rb=take(&s,f),*g=take(&s,d),*z=take(&s,d);
    CHECK(positive(q,n,false,s));CHECK(positive(r,m,true,s));
    CHECK(spectrum_check(a,b,q,n,m,disc,false,s));
    tr(b,bt,n,m);
    CHECK(solve(r,bt,rb,m,n,s));
    product(b,rb,g,n,m,n);sym(g,n);
    copyd(x,q,d);copyd(z,a,d);
    if(!disc)CHECK(cayley(z,g,x,n,s));
    CHECK(doubling(z,g,x,n,s));
    CHECK(positive(x,n,false,s));
    double *lhs=take(&s,e),*rhs=take(&s,f),*at=take(&s,d),*t=take(&s,d);
    product(bt,x,rb,m,n,n);
    if(disc){
        product(rb,a,rhs,m,n,n);product(rb,b,lhs,m,n,m);
        LOOP(i,e)lhs[i]+=r[i];
        sym(lhs,m);
    }else{copyd(lhs,r,e);copyd(rhs,rb,f);}
    CHECK(solve(lhs,rhs,gain,m,n,s));
    product(b,gain,z,n,m,n);
    LOOP(i,d)z[i]=a[i]-z[i];
    CHECK(spectrum_check(z,b,q,n,m,disc,true,s));
    tr(a,at,n,n);
    product(x,z,t,n,n,n);
    if(disc)product(at,t,g,n,n,n);else product(at,x,g,n,n,n);
    double den=fn(q,d)+fn(g,d)+(disc?fn(x,d):fn(t,d));
    if(!isfinite(den))return RANGE;
    LOOP(i,d)g[i]+=q[i]+(disc?-x[i]:t[i]);
    s.diag[2]=fn(g,d)/(den?den:1);
    return s.diag[2]<=1e-9?OK:NUM;
}
code vmar_nah_layout(vmar_nah_op op,size_t n,size_t m,size_t sizes[4]){
    CHECK(env());
    if(!sizes||op<1||op>8)return ARG;
    if(!n||!m||((op<=2||op==5||op==6)&&n!=m))return DIM;
    size_t k=n>m?n:m,kk,real,ix,bytes;
    if(!mul(k,k,&kk)||!mul(kk,op==1?6:op>=7?48:op==2?38:15,&real)
       ||!plus(real,64,&real)||!plus(real,64*k,&real)||!mul(real,sizeof(double),&bytes))return CAP;
    ix=16*k+16;
    size_t d=n*n,e=m*m,f=n*m;
    sizes[0]=op<=2?d:op<=4?d+e+f:op<=6?2*d:2*d+e+f;
    sizes[1]=(op==1?2*d+2*n:op>=7?d+f:f)+6;
    sizes[2]=real;sizes[3]=ix;
    return OK;
}
code vmar_nah_run(vmar_nah_op op,size_t n,size_t m,size_t budget,
 const double *input,size_t ni,double *output,size_t no,vmar_na_work w){
    size_t sizes[4];
    CHECK(vmar_nah_layout(op,n,m,sizes));
    if(!input||!output||!budget||budget==SIZE_MAX)return ARG;
    if(ni!=sizes[0]||no!=sizes[1])return CAP;
    if(!w.real.data||!w.index||w.real.capacity<sizes[2]||w.index_capacity<sizes[3])return WS;
    span v[4];
    CHECK(interval(input,ni,sizeof(double),v));
    CHECK(interval(output,no,sizeof(double),v+1));
    CHECK(interval(w.real.data,w.real.capacity,sizeof(double),v+2));
    CHECK(interval(w.index,w.index_capacity,sizeof(size_t),v+3));
    LOOP(i,4)LOOP(j,i)if(overlap(v[i],v[j]))return ALIAS;
    if(!finite_all(input,ni))return NF;
    double *x=w.real.data,*diag=x+no-6;
    memset(diag,0,6*sizeof(double));
    arena s={x+no,w.index,budget,diag};
    if(op==1){
        size_t d=n*n;
        CHECK(schur(input,x,x+d,x+2*d,x+2*d+n,n,s));
        double *qt=s.p,*t=qt+d,*r=t+d;
        tr(x,qt,n,n);product(x,x+d,t,n,n,n);product(t,qt,r,n,n,n);
        LOOP(i,d)r[i]-=input[i];
        double norm=fn(input,d);
        if(!isfinite(norm))return RANGE;
        diag[2]=fn(r,d)/(norm?norm:1);
        product(qt,x,r,n,n,n);
        LOOP(i,n)r[i*n+i]-=1;
        diag[3]=fn(r,d);
        if(diag[2]>1e-9||diag[3]>1e-9)return NUM;
    }else if(op==2){CHECK(exponential(input,x,n,s));}
    else if(op<=6){CHECK(syl(input,x,n,m,op%2==0,op>=5,s));}
    else {CHECK(riccati(input,x,n,m,op==8,s));}
    if(!finite_all(x,no))return RANGE;
    copyd(output,x,no);
    return OK;
}
void vmar_nah_ffi_v1(const int32_t r[7],const double *a,double *x,int32_t *status){
    if(!status)return;
    if(!r||r[0]!=10000||r[2]<=0||r[3]<=0||r[4]<=0){*status=ARG;return;}
    size_t sz[4];
    *status=vmar_nah_layout(r[1],r[2],r[3],sz);
    if(*status)return;
    if(r[5]<0||r[6]<0||sz[0]!=(size_t)r[5]||sz[1]!=(size_t)r[6]){*status=CAP;return;}
    double *p=malloc(sz[2]*sizeof *p);
    size_t *i=malloc(sz[3]*sizeof *i);
    *status=(!p||!i)?15:(int32_t)vmar_nah_run(r[1],r[2],r[3],r[4],a,sz[0],x,sz[1],
        (vmar_na_work){{p,sz[2]},i,sz[3]});
    free(i);free(p);
}
