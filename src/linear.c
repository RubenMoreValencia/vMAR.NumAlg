#include "linear_internal.h"
#define ZERO VMAR_NA_ERR_ZERO_PIVOT
#define RANGE VMAR_NA_ERR_RANGE
#define RANK VMAR_NA_ERR_RANK_POLICY
#define NUM VMAR_NA_ERR_NUMERICAL
/* Internal scaled representation: fraction in [0.5,1), exponent base 2.
Avoid dependence on the range of long double (not wider on all platforms). */
typedef struct {
    double f;
    int e;
} scaled;
static scaled sn(double f,int e) {
    if(f==0)return (scaled) {
        0,0
    };
    int q;
    f=frexp(f,&q);
    return (scaled) {
        f,e+q
    };
} static scaled sd(double x) {
    return sn(fabs(x),0);
} static scaled si(const na_int *a) {
    if(!a->n)return (scaled) {
        0,0
    };
    size_t n=a->n;
    double v=a->v[n-1];
    if(n>1)v+=ldexp((double)a->v[n-2],-32);
    if(n>2)v+=ldexp((double)a->v[n-3],-64);
    return sn(v,(int)(32*(n-1))-2148);
} static scaled sadd(scaled a,scaled b) {
    if(!a.f)return b;
    if(!b.f)return a;
    if(a.e<b.e) {
        scaled t=a;
        a=b;
        b=t;
    }
    return sn(a.f+ldexp(b.f,b.e-a.e),a.e);
} static scaled smul(scaled a,scaled b) {
    return sn(a.f*b.f,a.e+b.e);
} static int scmp(scaled a,scaled b) {
    if(!a.f)return b.f?-1:0;
    if(!b.f)return 1;
    if(a.e!=b.e)return a.e>b.e?1:-1;
    return (a.f>b.f)-(a.f<b.f);
} static scaled smax(scaled a,scaled b) {
    return scmp(a,b)>=0?a:b;
} static double sratio(scaled a,scaled b) {
    return !a.f?0:!b.f?INFINITY:ldexp(a.f/b.f,a.e-b.e);
} static vmar_na_status ratio_round(const na_int *a,const na_int *b,double *out);
static vmar_na_status divacc(const na_int *a,double b,double *out) {
    if(!b)return ZERO;
    na_int d= {
        0
    };
    na_product(&d,fabs(b),1,1);
    double v;
    CHECK(ratio_round(a,&d,&v));
    *out=copysign(v,(a->sign<0)!=(signbit(b)!=0)?-1.0:1.0);
    if(!a->n)*out=0;
    return OK;
}
/* C23 fma is a single-round primitive, not an external algebra engine.
Exact accumulator for zero cases preserves the A convention for signed underflow. */
static vmar_na_status update(double a,double b,double c,double *out) {
    double v=fma(-b,c,a);
    if(!isfinite(v))return RANGE;
    if(v==0) {
        na_int z= {
            0
        };
        na_product(&z,a,1,1);
        na_product(&z,b,c,-1);
        return na_round(&z,out);
    }
    *out=v;
    return OK;
} static void load(view a,double *d) {
    for(size_t i=0;i<a.m;i++)for(size_t j=0;j<a.n;j++)d[i*a.n+j]=get(a,i,j);
} static void save(view a,const double *d) {
    for(size_t i=0;i<a.m;i++)for(size_t j=0;j<a.n;j++)((double*)a.p)[i*a.r+j*a.c]=d[i*a.n+j];
} static vmar_na_status object(const void *p,size_t n,size_t cap,size_t width,span *s) {
    if(!p)return ARG;
    if(n>cap)return CAP;
    span z;
    CHECK(interval(p,cap,width,&z));
    return interval(p,n,width,s);
}
/* All external spans checked before workspace is touched. */
static vmar_na_status bguard(const span *in,size_t ni,const span *out,size_t no,vmar_na_work w,size_t m,size_t n,size_t p) {
    span wr= {
        0
    },wi= {
        0
    };
    size_t d,i;
    CHECK(vmar_nab_workspace_required(m,n,p,&d,&i));
    for(size_t j=0;j<no;j++) {
        for(size_t k=0;k<ni;k++)if(overlap(out[j],in[k]))return ALIAS;
        for(size_t k=0;k<j;k++)if(overlap(out[j],out[k]))return ALIAS;
    }
    if(w.real.data)CHECK(interval(w.real.data,w.real.capacity,sizeof(double),&wr));
    if(w.index)CHECK(interval(w.index,w.index_capacity,sizeof(size_t),&wi));
    if(overlap(wr,wi))return ALIAS;
    for(size_t j=0;j<ni;j++)if(overlap(wr,in[j])||overlap(wi,in[j]))return ALIAS;
    for(size_t j=0;j<no;j++)if(overlap(wr,out[j])||overlap(wi,out[j]))return ALIAS;
    if(!w.real.data||!w.index||w.real.capacity<d||w.index_capacity<i)return WS;
    return OK;
} vmar_na_status vmar_nab_workspace_required(size_t m,size_t n,size_t p,size_t *d,size_t *ix) {
    CHECK(env());
    if(!d||!ix)return ARG;
    if(!m||!n||!p)return DIM;
    span a,b;
    CHECK(interval(d,1,sizeof *d,&a));
    CHECK(interval(ix,1,sizeof *ix,&b));
    if(overlap(a,b))return ALIAS;
    size_t mn,np,mp,s,t,u,v,bytes;
    if(!mul(m,n,&mn)||!mul(n,p,&np)||!mul(m,p,&mp)||!plus(mn,np,&t)||!plus(t,mp,&t)||!mul(t,8,&t)||!plus(m,n,&s)||!plus(s,p,&s)||!mul(s,16,&u)||!plus(t,u,&t)||!plus(t,64,&t)||!mul(s,4,&v)||!plus(v,16,&v)||!mul(t,sizeof(double),&bytes)||!mul(v,sizeof(size_t),&bytes))return CAP;
    *d=t;
    *ix=v;
    return OK;
} static vmar_na_status permcheck(vmar_na_perm p,size_t n) {
    if(p.length!=n)return DIM;
    for(size_t i=0;i<n;i++) {
        if(p.data[i]>=n)return ARG;
        for(size_t j=0;j<i;j++)if(p.data[i]==p.data[j])return ARG;
    }
    return OK;
} static vmar_na_status permin(vmar_na_perm p,size_t n,span *s) {
    if(p.length!=n)return DIM;
    return object(p.data,n,p.capacity,sizeof(size_t),s);
} static vmar_na_status permout(vmar_na_perm_mut p,size_t n,span *s) {
    return permin((vmar_na_perm) {
        p.data,p.length,p.capacity
    },n,s);
} static vmar_na_status triangle_check(view a,int lower,int unit) {
    for(size_t i=0;i<a.m;i++)for(size_t j=0;j<a.n;j++)if((lower?j<=i:j>=i)&&!(unit&&i==j)&&!isfinite(get(a,i,j)))return NF;
    return OK;
} static vmar_na_status tri(view a,int lower,int unit,int trans,double *x,size_t p) {
    size_t n=a.m;
    int forward=lower!=trans;
    for(size_t k=0;k<n;k++) {
        size_t i=forward?k:n-1-k;
        double d=unit?1:get(a,i,i);
        if(!d)return ZERO;
        for(size_t j=0;j<p;j++) {
            na_int z= {
                0
            };
            na_product(&z,x[i*p+j],1,1);
            for(size_t l=0;l<k;l++) {
                size_t h=forward?l:n-1-l;
                na_product(&z,trans?get(a,h,i):get(a,i,h),x[h*p+j],-1);
            }
            CHECK(divacc(&z,d,&x[i*p+j]));
        }
    }
    return OK;
} static view dense(double *d,size_t m,size_t n) {
    return (view) {
        d,m,n,n,1,m*n
    };
} static vmar_na_status solve_lu(view a,vmar_na_perm p,view b,double *x) {
    for(size_t i=0;i<a.m;i++)for(size_t j=0;j<b.n;j++)x[i*b.n+j]=get(b,p.data[i],j);
    CHECK(tri(a,1,1,0,x,b.n));
    return tri(a,0,0,0,x,b.n);
} vmar_na_status vmar_nab_tri_solve(vmar_na_mat tt,vmar_na_triangle tr,int unit,vmar_na_transpose_mode trans,vmar_na_mat bb,vmar_na_mat_mut xx,vmar_na_work w) {
    CHECK(env());
    if(!tt.data||!bb.data||!xx.data)return ARG;
    if((tr!=VMAR_NA_LOWER&&tr!=VMAR_NA_UPPER)||(unit!=0&&unit!=1)||(trans!=VMAR_NA_NO_TRANS&&trans!=VMAR_NA_TRANS))return ARG;
    view a=mat(tt),b=mat(bb),x=mm(xx);
    span in[2],out;
    CHECK(validate(a,in));
    CHECK(validate(b,in+1));
    CHECK(validate(x,&out));
    if(a.m!=a.n||a.m!=b.m||!same(b,x))return DIM;
    CHECK(bguard(in,2,&out,1,w,a.m,a.n,b.n));
    CHECK(triangle_check(a,tr==VMAR_NA_LOWER,unit));
    CHECK(na_view_is_finite(b));
    load(b,w.real.data);
    CHECK(tri(a,tr==VMAR_NA_LOWER,unit,trans==VMAR_NA_TRANS,w.real.data,b.n));
    save(x,w.real.data);
    return OK;
} vmar_na_status vmar_nab_lu(vmar_na_mat aa,vmar_na_mat_mut ll,vmar_na_perm_mut pp,vmar_na_work w) {
    CHECK(env());
    if(!aa.data||!ll.data||!pp.data)return ARG;
    view a=mat(aa),l=mm(ll);
    span in,out[2];
    CHECK(validate(a,&in));
    CHECK(validate(l,out));
    if(a.m!=a.n||!same(a,l))return DIM;
    size_t n=a.n;
    CHECK(permout(pp,n,out+1));
    CHECK(bguard(&in,1,out,2,w,n,n,1));
    CHECK(na_view_is_finite(a));
    double *d=w.real.data;
    size_t *p=w.index;
    load(a,d);
    for(size_t i=0;i<n;i++)p[i]=i;
    for(size_t k=0;k<n;k++) {
        size_t pivot=k;
        for(size_t i=k+1;i<n;i++)if(fabs(d[i*n+k])>fabs(d[pivot*n+k]))pivot=i;
        if(!d[pivot*n+k])return ZERO;
        if(pivot!=k) {
            for(size_t j=0;j<n;j++) {
                double t=d[k*n+j];
                d[k*n+j]=d[pivot*n+j];
                d[pivot*n+j]=t;
            }
            size_t t=p[k];
            p[k]=p[pivot];
            p[pivot]=t;
        }
        for(size_t i=k+1;i<n;i++) {
            d[i*n+k]/=d[k*n+k];
            for(size_t j=k+1;j<n;j++)CHECK(update(d[i*n+j],d[i*n+k],d[k*n+j],&d[i*n+j]));
        }
    }
    save(l,d);
    memcpy(pp.data,p,n*sizeof *p);
    return OK;
} vmar_na_status vmar_nab_lu_solve(vmar_na_mat ll,vmar_na_perm p,vmar_na_mat bb,vmar_na_mat_mut xx,vmar_na_work w) {
    CHECK(env());
    if(!ll.data||!p.data||!bb.data||!xx.data)return ARG;
    view a=mat(ll),b=mat(bb),x=mm(xx);
    span in[3],out;
    CHECK(validate(a,in));
    CHECK(validate(b,in+1));
    CHECK(validate(x,&out));
    if(a.m!=a.n||a.m!=b.m||!same(b,x))return DIM;
    CHECK(permin(p,a.n,in+2));
    CHECK(bguard(in,3,&out,1,w,a.m,a.n,b.n));
    CHECK(permcheck(p,a.n));
    CHECK(na_view_is_finite(a));
    CHECK(na_view_is_finite(b));
    CHECK(solve_lu(a,p,b,w.real.data));
    save(x,w.real.data);
    return OK;
} vmar_na_status vmar_nab_cholesky(vmar_na_mat aa,vmar_na_mat_mut ll,vmar_na_work w) {
    CHECK(env());
    if(!aa.data||!ll.data)return ARG;
    view a=mat(aa),l=mm(ll);
    span in,out;
    CHECK(validate(a,&in));
    CHECK(validate(l,&out));
    if(a.m!=a.n||!same(a,l))return DIM;
    size_t n=a.n;
    CHECK(bguard(&in,1,&out,1,w,n,n,1));
    CHECK(na_view_is_finite(a));
    for(size_t i=0;i<n;i++)for(size_t j=0;j<i;j++)if(get(a,i,j)!=get(a,j,i))return VMAR_NA_ERR_NOT_SYMMETRIC;
    double *d=w.real.data;
    memset(d,0,n*n*sizeof *d);
    for(size_t j=0;j<n;j++)for(size_t i=j;i<n;i++) {
        na_int z= {
            0
        };
        na_product(&z,get(a,i,j),1,1);
        for(size_t k=0;k<j;k++)na_product(&z,d[i*n+k],d[j*n+k],-1);
        if(i==j) {
            if(z.sign<=0)return VMAR_NA_ERR_NOT_POSDEF;
            CHECK(na_sqrt(&z,&d[i*n+j]));
            if(!d[i*n+j])return VMAR_NA_ERR_NOT_POSDEF;
        }
        else CHECK(divacc(&z,d[j*n+j],&d[i*n+j]));
    }
    save(l,d);
    return OK;
} vmar_na_status vmar_nab_cholesky_solve(vmar_na_mat ll,vmar_na_mat bb,vmar_na_mat_mut xx,vmar_na_work w) {
    CHECK(env());
    if(!ll.data||!bb.data||!xx.data)return ARG;
    view a=mat(ll),b=mat(bb),x=mm(xx);
    span in[2],out;
    CHECK(validate(a,in));
    CHECK(validate(b,in+1));
    CHECK(validate(x,&out));
    if(a.m!=a.n||a.m!=b.m||!same(b,x))return DIM;
    CHECK(bguard(in,2,&out,1,w,a.m,a.n,b.n));
    CHECK(triangle_check(a,1,0));
    CHECK(na_view_is_finite(b));
    for(size_t i=0;i<a.n;i++)if(get(a,i,i)<=0)return VMAR_NA_ERR_NOT_POSDEF;
    load(b,w.real.data);
    CHECK(tri(a,1,0,0,w.real.data,b.n));
    CHECK(tri(a,1,0,1,w.real.data,b.n));
    save(x,w.real.data);
    return OK;
}
/* Compact Householder: implicit leading 1, tail in QR, tau in [0,2]. */
static vmar_na_status reflector(view qr,size_t k,double tau,double *x,size_t p) {
    if(tau==0)return OK;
    for(size_t j=0;j<p;j++) {
        na_int z= {
            0
        };
        na_product(&z,x[k*p+j],1,1);
        for(size_t i=k+1;i<qr.m;i++)na_product(&z,get(qr,i,k),x[i*p+j],1);
        double s;
        vmar_na_status st=na_round(&z,&s);
        int delta=0;
        if(st==RANGE||(st==OK&&fabs(s)<DBL_MIN&&z.n)) {
            scaled dot=si(&z);
            int e=dot.e>1023?1023:dot.e< -1021?-1021:dot.e;
            delta=dot.e-e;
            s=copysign(ldexp(dot.f,e),z.sign<0?-1.0:1.0);
        }
        else if(st!=OK)return st;
        for(size_t i=k;i<qr.m;i++) {
            double h=ldexp(i==k?tau:tau*get(qr,i,k),delta);
            if(!isfinite(h))return RANGE;
            CHECK(update(x[i*p+j],h,s,&x[i*p+j]));
        }
    }
    return OK;
} static int intmagcmp(const na_int *a,const na_int *b);
static vmar_na_status qr_input(view a,view t) {
    if(t.m!=(a.m<a.n?a.m:a.n))return DIM;
    CHECK(na_view_is_finite(a));
    CHECK(na_view_is_finite(t));
    for(size_t i=0;i<t.m;i++)if(get(t,i,0)<0||get(t,i,0)>2)return ARG;
    return OK;
} static vmar_na_status qr_factor(vmar_na_mat aa,vmar_na_mat_mut qq,vmar_na_vec_mut tt,vmar_na_perm_mut pp,vmar_na_work w,bool pivoting) {
    CHECK(env());
    if(!aa.data||!qq.data||!tt.data||!pp.data)return ARG;
    view a=mat(aa),q=mm(qq),t=vm(tt);
    span in,out[3];
    CHECK(validate(a,&in));
    CHECK(validate(q,out));
    CHECK(validate(t,out+1));
    size_t m=a.m,n=a.n,k=m<n?m:n;
    if(!same(a,q)||t.m!=k)return DIM;
    CHECK(permout(pp,n,out+2));
    CHECK(bguard(&in,1,out,3,w,m,n,1));
    CHECK(na_view_is_finite(a));
    double *d=w.real.data,*tau=d+m*n;
    size_t *p=w.index;
    load(a,d);
    for(size_t j=0;j<n;j++)p[j]=j;
    for(size_t j=0;j<k;j++) {
        size_t pivot=j;
        na_int best= {
            0
        };
        for(size_t l=j;pivoting&&l<n;l++) {
            na_int z= {
                0
            };
            for(size_t i=j;i<m;i++)na_product(&z,d[i*n+l],d[i*n+l],1);
            if(intmagcmp(&z,&best)>0) {
                best=z;
                pivot=l;
            }
        }
        if(pivot!=j) {
            for(size_t i=0;i<m;i++) {
                double h=d[i*n+j];
                d[i*n+j]=d[i*n+pivot];
                d[i*n+pivot]=h;
            }
            size_t h=p[j];
            p[j]=p[pivot];
            p[pivot]=h;
        }
        na_int tail= {
            0
        };
        for(size_t i=j+1;i<m;i++)na_product(&tail,d[i*n+j],d[i*n+j],1);
        tau[j]=0;
        if(!tail.n)continue;
        na_product(&tail,d[j*n+j],d[j*n+j],1);
        double norm;
        CHECK(na_sqrt(&tail,&norm));
        double x=d[j*n+j],alpha=-copysign(norm,x==0?1:x);
        scaled sq=si(&tail);
        if(sq.e%2) {
            sq.f*=2;
            sq.e--;
        }
        scaled ns=sn(sqrt(sq.f),sq.e/2);
        tau[j]=1+fmin(1,sratio(sd(x),ns));
        for(size_t i=j+1;i<m;i++) {
            double v=d[i*n+j];
            d[i*n+j]=copysign(sratio(sd(v),ns)/tau[j],(signbit(v)!=0)!=(signbit(x)!=0&&x!=0)?-1.0:1.0);
        }
        d[j*n+j]=alpha;
        view qr=dense(d,m,n);
        for(size_t l=j+1;l<n;l++) {
            double *v=tau+k;
            for(size_t i=0;i<m;i++)v[i]=d[i*n+l];
            CHECK(reflector(qr,j,tau[j],v,1));
            for(size_t i=j;i<m;i++)d[i*n+l]=v[i];
        }
    }
    save(q,d);
    save(t,tau);
    memcpy(pp.data,p,n*sizeof *p);
    return OK;
 }
vmar_na_status vmar_nab_qrcp(vmar_na_mat a,vmar_na_mat_mut q,vmar_na_vec_mut t,vmar_na_perm_mut p,vmar_na_work w){return qr_factor(a,q,t,p,w,true);}
__attribute__((visibility("hidden"))) vmar_na_status na_qr_unpivoted(vmar_na_mat a,vmar_na_mat_mut q,vmar_na_vec_mut t,vmar_na_perm_mut p,vmar_na_work w){return qr_factor(a,q,t,p,w,false);}
__attribute__((visibility("hidden"))) vmar_na_status na_ratio_signed(const na_int *a,const na_int *b,double *out){
    if(!b->n)return ZERO;
    double v; CHECK(ratio_round(a,b,&v));
    *out=a->n?copysign(v,a->sign==b->sign?1.0:-1.0):0.0;return OK;
}
vmar_na_status vmar_nab_qr_form_q(vmar_na_mat aa,vmar_na_vec tt,vmar_na_mat_mut qq,vmar_na_work w) {
    CHECK(env());
    if(!aa.data||!tt.data||!qq.data)return ARG;
    view a=mat(aa),t=vec(tt),q=mm(qq);
    span in[2],out;
    CHECK(validate(a,in));
    CHECK(validate(t,in+1));
    CHECK(validate(q,&out));
    size_t k=a.m<a.n?a.m:a.n;
    if(t.m!=k||q.m!=a.m||q.n!=k)return DIM;
    CHECK(bguard(in,2,&out,1,w,a.m,a.n,1));
    CHECK(qr_input(a,t));
    double *d=w.real.data;
    memset(d,0,q.m*q.n*sizeof *d);
    for(size_t i=0;i<k;i++)d[i*k+i]=1;
    for(size_t j=k;j--;)CHECK(reflector(a,j,get(t,j,0),d,k));
    save(q,d);
    return OK;
} static bool rankpolicy(vmar_na_rank_policy p) {
    return isfinite(p.atol)&&isfinite(p.rtol)&&p.atol>=0&&p.rtol>=0;
}
/* Compare exact binary64 products using integer limbs, not the rounded threshold. */
static int intmagcmp(const na_int *a,const na_int *b) {
    if(a->n!=b->n)return a->n>b->n?1:-1;
    for(size_t i=a->n;i--;)if(a->v[i]!=b->v[i])return a->v[i]>b->v[i]?1:-1;
    return 0;
} static vmar_na_status rankqr(view a,vmar_na_rank_policy p,vmar_na_rank_info *r) {
    size_t k=a.m<a.n?a.m:a.n;
    double mx=0;
    for(size_t i=0;i<k;i++)mx=fmax(mx,fabs(get(a,i,i)));
    na_int z= {
        0
    },ab= {
        0
    };
    na_product(&z,p.rtol,mx,1);
    na_product(&ab,p.atol,1,1);
    if(intmagcmp(&ab,&z)>0)z=ab;
    CHECK(na_round(&z,&r->threshold));
    r->rank=0;
    for(size_t i=0;i<k;i++) {
        na_int d= {
            0
        };
        na_product(&d,fabs(get(a,i,i)),1,1);
        if(intmagcmp(&d,&z)<=0)break;
        r->rank++;
    }
    return OK;
} vmar_na_status vmar_nab_qr_rank(vmar_na_mat aa,vmar_na_rank_policy p,vmar_na_rank_info *out) {
    CHECK(env());
    if(!aa.data||!out)return ARG;
    if(!rankpolicy(p))return ARG;
    view a=mat(aa);
    span in,o;
    CHECK(validate(a,&in));
    CHECK(object(out,1,1,sizeof *out,&o));
    if(overlap(in,o))return ALIAS;
    CHECK(na_view_is_finite(a));
    vmar_na_rank_info r= {
        0
    };
    CHECK(rankqr(a,p,&r));
    *out=r;
    return OK;
} static vmar_na_status lsproject(vmar_na_mat aa,vmar_na_vec tt,vmar_na_perm p,vmar_na_rank_policy policy,vmar_na_mat bb,vmar_na_mat_mut xx,vmar_na_work w,int project) {
    CHECK(env());
    if(!aa.data||!tt.data||!bb.data||!xx.data||(!project&&!p.data))return ARG;
    if(!rankpolicy(policy))return ARG;
    view a=mat(aa),t=vec(tt),b=mat(bb),x=mm(xx);
    span in[4],out;
    CHECK(validate(a,in));
    CHECK(validate(t,in+1));
    CHECK(validate(b,in+2));
    CHECK(validate(x,&out));
    if(a.m<a.n||t.m!=a.n||b.m!=a.m||x.m!=(project?a.m:a.n)||x.n!=b.n)return DIM;
    if(!project)CHECK(permin(p,a.n,in+3));
    CHECK(bguard(in,project?3:4,&out,1,w,a.m,a.n,b.n));
    if(!project)CHECK(permcheck(p,a.n));
    CHECK(qr_input(a,t));
    CHECK(na_view_is_finite(b));
    vmar_na_rank_info r;
    CHECK(rankqr(a,policy,&r));
    if(r.rank!=a.n)return RANK;
    double *d=w.real.data;
    load(b,d);
    for(size_t j=0;j<a.n;j++)CHECK(reflector(a,j,get(t,j,0),d,b.n));
    if(project) {
        memset(d+a.n*b.n,0,(a.m-a.n)*b.n*sizeof *d);
        for(size_t j=a.n;j--;)CHECK(reflector(a,j,get(t,j,0),d,b.n));
        save(x,d);
    }
    else {
        view upper=a;
        upper.m=a.n;
        CHECK(tri(upper,0,0,0,d,b.n));
        double *y=d+b.m*b.n;
        for(size_t i=0;i<a.n;i++)for(size_t j=0;j<b.n;j++)y[p.data[i]*b.n+j]=d[i*b.n+j];
        save(x,y);
    }
    return OK;
} vmar_na_status vmar_nab_lstsq(vmar_na_mat a,vmar_na_vec t,vmar_na_perm p,vmar_na_rank_policy policy,vmar_na_mat b,vmar_na_mat_mut x,vmar_na_work w) {
    return lsproject(a,t,p,policy,b,x,w,0);
} vmar_na_status vmar_nab_project(vmar_na_mat a,vmar_na_vec t,vmar_na_rank_policy policy,vmar_na_mat b,vmar_na_mat_mut x,vmar_na_work w) {
    return lsproject(a,t,(vmar_na_perm) {
        0
    },policy,b,x,w,1);
} vmar_na_status vmar_nab_lu_logdet(vmar_na_mat aa,vmar_na_perm p,vmar_na_logdet *out,vmar_na_work w) {
    CHECK(env());
    if(!aa.data||!p.data||!out)return ARG;
    view a=mat(aa);
    span in[2],o;
    CHECK(validate(a,in));
    if(a.m!=a.n)return DIM;
    CHECK(permin(p,a.n,in+1));
    CHECK(object(out,1,1,sizeof *out,&o));
    CHECK(bguard(in,2,&o,1,w,a.m,a.n,1));
    CHECK(permcheck(p,a.n));
    CHECK(na_view_is_finite(a));
    int sign=1;
    na_int z= {
        0
    };
    for(size_t i=0;i<a.n;i++) {
        double d=get(a,i,i);
        if(!d)return ZERO;
        if(d<0)sign=-sign;
        for(size_t j=0;j<i;j++)if(p.data[j]>p.data[i])sign=-sign;
        na_product(&z,log(fabs(d)),1,1);
    }
    vmar_na_logdet v= {
        .sign=sign
    };
    CHECK(na_round(&z,&v.logabs));
    *out=v;
    return OK;
} static scaled rownorm(view a) {
    scaled mx= {
        0
    };
    for(size_t i=0;i<a.m;i++) {
        na_int z= {
            0
        };
        for(size_t j=0;j<a.n;j++)na_product(&z,fabs(get(a,i,j)),1,1);
        mx=smax(mx,si(&z));
    }
    return mx;
} static vmar_na_status condition(view a,view lu,vmar_na_perm p,double *out,double *d) {
    size_t n=a.n;
    double *x=d,*f=d+n,*e=d+2*n;
    for(size_t i=0;i<n;i++) {
        f[i]=0;
        e[i]=0;
    }
    for(size_t j=0;j<n;j++) {
        int shift=0;
        vmar_na_status st;
        for(;;) {
            for(size_t i=0;i<n;i++)x[i]=(p.data[i]==j)?ldexp(1,shift):0;
            st=tri(lu,1,1,0,x,1);
            if(st==OK)st=tri(lu,0,0,0,x,1);
            if(st!=RANGE||shift==-1074)break;
            shift=shift==0?-512:shift==-512?-1022:-1074;
        }
        if(st!=OK)return st;
        int nonzero=0;
        for(size_t i=0;i<n;i++) {
            scaled term=sd(x[i]);
            if(term.f) {
                term.e-=shift;
                nonzero=1;
            }
            scaled v=sadd((scaled) {
                f[i],(int)e[i]
            },term);
            f[i]=v.f;
            e[i]=v.e;
        }
        if(!nonzero)return NUM;
    }
    scaled inv= {
        0
    };
    for(size_t i=0;i<n;i++)inv=smax(inv,(scaled) {
        f[i],(int)e[i]
    });
    scaled c=smul(rownorm(a),inv);
    if(!c.f)return NUM;
    *out=fmin(1,sratio(sd(1),c));
    return OK;
} vmar_na_status vmar_nab_lu_rcond_inf(vmar_na_mat aa,vmar_na_mat ll,vmar_na_perm p,double *out,vmar_na_work w) {
    CHECK(env());
    if(!aa.data||!ll.data||!p.data||!out)return ARG;
    view a=mat(aa),l=mat(ll);
    span in[3],o;
    CHECK(validate(a,in));
    CHECK(validate(l,in+1));
    if(a.m!=a.n||!same(a,l))return DIM;
    CHECK(permin(p,a.n,in+2));
    CHECK(object(out,1,1,sizeof *out,&o));
    CHECK(bguard(in,3,&o,1,w,a.m,a.n,1));
    CHECK(permcheck(p,a.n));
    CHECK(na_view_is_finite(a));
    CHECK(na_view_is_finite(l));
    double v;
    CHECK(condition(a,l,p,&v,w.real.data));
    *out=v;
    return OK;
}
/* Exact quotient of integer magnitudes. Both operands have the same implicit
scale, which cancels. Normalize by a checked shift; each remaining shift
needs at most one extra bit over the divisor. RN-even including subnormal
and overflow ties. No rounded residual is used to compute eta/berr. */
static void shift1(na_int *a) {
    uint64_t carry=0;
    for(size_t i=0;i<a->n;i++) {
        uint64_t z=((uint64_t)a->v[i]<<1)|carry;
        a->v[i]=(uint32_t)z;
        carry=z>>32;
    }
    if(carry)a->v[a->n++]=(uint32_t)carry;
} static void subtract_mag(na_int *a,const na_int *b) {
    uint64_t borrow=0;
    for(size_t i=0;i<a->n;i++) {
        uint64_t x=a->v[i],y=(uint64_t)(i<b->n?b->v[i]:0)+borrow;
        a->v[i]=(uint32_t)(x-y);
        borrow=x<y;
    }
    while(a->n&&!a->v[a->n-1])a->n--;
} static int topbit(const na_int *a) {
    uint32_t v=a->v[a->n-1];
    int i=(int)(32*(a->n-1));
    while(v>>=1)i++;
    return i;
} static vmar_na_status shift_many(na_int *a,unsigned shift) {
    if(!a->n||!shift)return OK;
    unsigned w=shift/32,b=shift%32;
    na_int z= {
        0
    };
    if(a->n+w>NA_LIMBS)return CAP;
    uint64_t carry=0;
    for(size_t i=0;i<a->n;i++) {
        uint64_t v=((uint64_t)a->v[i]<<b)|carry;
        z.v[i+w]=(uint32_t)v;
        carry=v>>32;
    }
    z.n=a->n+w;
    if(carry) {
        if(z.n==NA_LIMBS)return CAP;
        z.v[z.n++]=(uint32_t)carry;
    }
    z.sign=a->sign;
    *a=z;
    return OK;
} static vmar_na_status ratio_round(const na_int *a,const na_int *b,double *out) {
    if(!a->n) {
        *out=0;
        return OK;
    }
    if(!b->n)return ZERO;
    int e=topbit(a)-topbit(b);
    if(e>1024)return RANGE;
    if(e< -1075) {
        *out=0;
        return OK;
    }
    na_int r=*a,d=*b;
    if(e>=0) {
        CHECK(shift_many(&d,(unsigned)e));
        if(intmagcmp(&r,&d)<0) {
            e--;
            d=*b;
            if(e>=0) {
                CHECK(shift_many(&d,(unsigned)e));
            }
            else shift1(&r);
        }
    }
    else {
        CHECK(shift_many(&r,(unsigned)-e));
        if(intmagcmp(&r,&d)<0) {
            e--;
            shift1(&r);
        }
    }
    if(e>1023)return RANGE;
    if(e< -1075) {
        *out=0;
        return OK;
    }
    subtract_mag(&r,&d);
    if(e==-1075) {
        *out=r.n?DBL_TRUE_MIN:0;
        return OK;
    }
    int bits=e>=-1022?53:e+1075;
    uint64_t m=1;
    for(int i=1;i<bits;i++) {
        shift1(&r);
        m<<=1;
        if(intmagcmp(&r,&d)>=0) {
            subtract_mag(&r,&d);
            m++;
        }
    }
    shift1(&r);
    int c=intmagcmp(&r,&d);
    if(c>0||(c==0&&(m&1)))m++;
    double v=ldexp((double)m,e-bits+1);
    if(!isfinite(v))return RANGE;
    *out=v;
    return OK;
} static double ratio_exact(const na_int *a,const na_int *b) {
    double v;
    if(ratio_round(a,b,&v)!=OK)return INFINITY;
    return v;
} static vmar_na_status quality(view a,view x,view b,vmar_na_quality *q,double *res) {
    na_int rn= {
        0
    },den= {
        0
    };
    double bn=0,xn=0;
    *q=(vmar_na_quality) {
        0
    };
    for(size_t j=0;j<x.m;j++)xn=fmax(xn,fabs(get(x,j,0)));
    for(size_t i=0;i<a.m;i++) {
        na_int z= {
            0
        },d= {
            0
        },row= {
            0
        };
        double bi=get(b,i,0);
        bn=fmax(bn,fabs(bi));
        na_product(&z,bi,1,1);
        na_product(&d,fabs(bi),1,1);
        for(size_t j=0;j<a.n;j++) {
            double v=get(a,i,j),u=get(x,j,0);
            na_product(&z,v,u,-1);
            na_product(&d,fabs(v),fabs(u),1);
            na_product(&row,fabs(v),xn,1);
        }
        if(intmagcmp(&z,&rn)>0)rn=z;
        if(intmagcmp(&row,&den)>0)den=row;
        q->berr=fmax(q->berr,ratio_exact(&z,&d));
        if(res)CHECK(na_round(&z,res+i));
    }
    na_product(&den,bn,1,1);
    q->eta_inf=ratio_exact(&rn,&den);
    if(!isfinite(q->eta_inf)||!isfinite(q->berr))return NUM;
    q->available=VMAR_NA_HAS_ETA|VMAR_NA_HAS_BERR;
    return OK;
} vmar_na_status vmar_nab_solution_quality(vmar_na_mat aa,vmar_na_vec xx,vmar_na_vec bb,vmar_na_quality *out,vmar_na_work w) {
    CHECK(env());
    if(!aa.data||!xx.data||!bb.data||!out)return ARG;
    view a=mat(aa),x=vec(xx),b=vec(bb);
    span in[3],o;
    CHECK(validate(a,in));
    CHECK(validate(x,in+1));
    CHECK(validate(b,in+2));
    if(a.n!=x.m||a.m!=b.m)return DIM;
    CHECK(object(out,1,1,sizeof *out,&o));
    CHECK(bguard(in,3,&o,1,w,a.m,a.n,1));
    CHECK(na_view_is_finite(a));
    CHECK(na_view_is_finite(x));
    CHECK(na_view_is_finite(b));
    vmar_na_quality q;
    CHECK(quality(a,x,b,&q,NULL));
    *out=q;
    return OK;
} vmar_na_status vmar_nab_lu_refine(vmar_na_mat aa,vmar_na_mat ll,vmar_na_perm p,vmar_na_vec bb,vmar_na_vec initial,vmar_na_refine_config c,vmar_na_vec_mut xx,vmar_na_quality *out,vmar_na_work w) {
    CHECK(env());
    if(!aa.data||!ll.data||!p.data||!bb.data||!initial.data||!xx.data||!out)return ARG;
    if(!isfinite(c.eta_target)||!isfinite(c.rcond_warn)||c.eta_target<0||c.rcond_warn<0||c.rcond_warn>1)return ARG;
    view a=mat(aa),l=mat(ll),b=vec(bb),v=vec(initial),x=vm(xx);
    span in[5],o[2];
    CHECK(validate(a,in));
    CHECK(validate(l,in+1));
    CHECK(validate(b,in+2));
    CHECK(validate(v,in+3));
    CHECK(validate(x,o));
    size_t n=a.n;
    if(a.m!=n||!same(a,l)||b.m!=n||v.m!=n||x.m!=n)return DIM;
    CHECK(permin(p,n,in+4));
    CHECK(object(out,1,1,sizeof *out,o+1));
    CHECK(bguard(in,5,o,2,w,n,n,1));
    CHECK(permcheck(p,n));
    CHECK(na_view_is_finite(a));
    CHECK(na_view_is_finite(l));
    CHECK(na_view_is_finite(b));
    CHECK(na_view_is_finite(v));
    for(size_t i=0;i<n;i++)if(!get(l,i,i))return ZERO;
    double *d=w.real.data,*r=d+n,*delta=r+n,*candidate=delta+n;
    load(v,d);
    vmar_na_quality q;
    CHECK(quality(a,dense(d,n,1),b,&q,NULL));
    size_t it=0;
    uint32_t warnings=0;
    while(q.eta_inf>c.eta_target&&it<c.max_iterations) {
        vmar_na_quality next;
        vmar_na_status st=quality(a,dense(d,n,1),b,&next,r);
        if(st==OK)st=solve_lu(l,p,dense(r,n,1),delta);
        if(st==OK) {
            for(size_t j=0;j<n;j++) {
                st=update(d[j],-1,delta[j],candidate+j);
                if(st!=OK)break;
            }
        }
        if(st==RANGE) {
            warnings|=VMAR_NA_WARN_CORRECTION_RANGE;
            break;
        }
        if(st!=OK)return st;
        CHECK(quality(a,dense(candidate,n,1),b,&next,NULL));
        if(!(next.eta_inf<q.eta_inf)) {
            warnings|=VMAR_NA_WARN_STAGNATION;
            break;
        }
        memcpy(d,candidate,n*sizeof *d);
        q=next;
        it++;
    }
    if(q.eta_inf>c.eta_target&&it==c.max_iterations)warnings|=VMAR_NA_WARN_BUDGET;
    double rc;
    vmar_na_status cs=condition(a,l,p,&rc,r);
    if(cs==OK) {
        q.rcond_inf=rc;
        q.available|=VMAR_NA_HAS_RCOND;
        if(rc<=fmax(n*0x1p-53,c.rcond_warn))warnings|=VMAR_NA_WARN_ILL_CONDITIONED;
        if(!rc)warnings|=VMAR_NA_WARN_RCOND_ROUNDED_ZERO;
    }
    else if(cs!=RANGE&&cs!=NUM)return cs;
    q.iterations=it;
    q.warnings=warnings;
    save(x,d);
    *out=q;
    return OK;
}
