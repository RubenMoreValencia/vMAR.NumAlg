#include "exact.h"
#include <string.h>
/* All magnitudes use units 2^-2148. Products use two 53-bit significands. */
static uint64_t bits(double x){uint64_t b;memcpy(&b,&x,8);return b;}
static double val(uint64_t b){double x;memcpy(&x,&b,8);return x;}
static void decode(uint64_t b,uint64_t *m,unsigned *s){unsigned e=(unsigned)((b>>52)&2047);*m=(b&UINT64_C(0xfffffffffffff))|(e?UINT64_C(1)<<52:0);*s=e?e-1:0;}
static void trim(na_int *a){while(a->n && !a->v[a->n-1])--a->n;if(!a->n)a->sign=0;}
static int cmp(const na_int *a,const na_int *b){if(a->n!=b->n)return a->n>b->n?1:-1;for(size_t i=a->n;i--;){if(a->v[i]!=b->v[i])return a->v[i]>b->v[i]?1:-1;}return 0;}
static void addmag(na_int *a,const na_int *b){size_t n=a->n>b->n?a->n:b->n;uint64_t carry=0;for(size_t i=0;i<n;i++){uint64_t z=(uint64_t)(i<a->n?a->v[i]:0)+(i<b->n?b->v[i]:0)+carry;a->v[i]=(uint32_t)z;carry=z>>32;}a->n=n;if(carry)a->v[a->n++]=(uint32_t)carry;}
static void submag(na_int *a,const na_int *b){uint64_t borrow=0;for(size_t i=0;i<a->n;i++){uint64_t x=a->v[i],y=(i<b->n?b->v[i]:0)+borrow;a->v[i]=(uint32_t)(x-y);borrow=x<y;}trim(a);}
static void add(na_int *a,na_int *b){if(!b->n)return;if(!a->n){*a=*b;return;}if(a->sign==b->sign){addmag(a,b);return;}if(cmp(a,b)>=0)submag(a,b);else{submag(b,a);*a=*b;}}
static na_int prod(uint64_t x,uint64_t y,unsigned shift,int sign){na_int r={0};if(!x||!y)return r;uint32_t p[4]={0},u[2]={(uint32_t)x,(uint32_t)(x>>32)},v[2]={(uint32_t)y,(uint32_t)(y>>32)};for(unsigned i=0;i<2;i++){uint64_t c=0;for(unsigned j=0;j<2;j++){uint64_t z=(uint64_t)u[i]*v[j]+p[i+j]+c;p[i+j]=(uint32_t)z;c=z>>32;}p[i+2]=(uint32_t)c;}unsigned w=shift/32,k=shift%32;uint64_t c=0;for(unsigned i=0;i<4;i++){uint64_t z=((uint64_t)p[i]<<k)|c;r.v[w+i]=(uint32_t)z;c=z>>32;}r.v[w+4]=(uint32_t)c;r.n=w+5;r.sign=sign;trim(&r);return r;}
/* Sparse product: only the five possibly occupied limbs are materialized.
 * Keep the existing canonical dense accumulator; carry/borrow propagates only
 * as needed. Opposite-sign larger products use the original dense subtraction. */
void na_product(na_int *a,double x,double y,int sign){
 uint64_t bx=bits(x),by=bits(y),mx,my;unsigned sx,sy;
 decode(bx,&mx,&sx);decode(by,&my,&sy);if(!mx||!my)return;
 int sg=((bx^by)>>63)?-sign:sign;
 uint32_t p[5]={0},u[2]={(uint32_t)mx,(uint32_t)(mx>>32)},v[2]={(uint32_t)my,(uint32_t)(my>>32)};
 for(unsigned i=0;i<2;i++){uint64_t c=0;for(unsigned j=0;j<2;j++){uint64_t z=(uint64_t)u[i]*v[j]+p[i+j]+c;p[i+j]=(uint32_t)z;c=z>>32;}p[i+2]=(uint32_t)c;}
 unsigned w=(sx+sy)/32,k=(sx+sy)%32;uint64_t carry=0;
 for(unsigned i=0;i<4;i++){uint64_t z=((uint64_t)p[i]<<k)|carry;p[i]=(uint32_t)z;carry=z>>32;}p[4]=(uint32_t)carry;
 size_t len=5;while(len&&!p[len-1])--len;size_t end=w+len;
 if(!a->n||a->sign==sg){
  size_t old=a->n;if(old<end){memset(a->v+old,0,(end-old)*sizeof(uint32_t));a->n=end;}
  carry=0;size_t i=w;for(;i<end;i++){uint64_t z=(uint64_t)a->v[i]+p[i-w]+carry;a->v[i]=(uint32_t)z;carry=z>>32;}
  while(carry&&i<a->n){uint64_t z=(uint64_t)a->v[i]+carry;a->v[i++]=(uint32_t)z;carry=z>>32;}
  if(carry){a->v[a->n++]=(uint32_t)carry;}a->sign=sg;return;
 }
 int order=0;if(a->n!=end)order=a->n>end?1:-1;else{
  for(size_t i=end;i-->w;){if(a->v[i]!=p[i-w]){order=a->v[i]>p[i-w]?1:-1;break;}}
  if(!order)for(size_t i=w;i--;){if(a->v[i]){order=1;break;}}
 }
 if(order<0){na_int z=prod(mx,my,sx+sy,sg);add(a,&z);return;}
 uint64_t borrow=0;size_t i=w;for(;i<end;i++){uint64_t xx=a->v[i],yy=(uint64_t)p[i-w]+borrow;a->v[i]=(uint32_t)(xx-yy);borrow=xx<yy;}
 while(borrow&&i<a->n){uint64_t xx=a->v[i];a->v[i++]=(uint32_t)(xx-borrow);borrow=xx<borrow;}
 trim(a);
}
static unsigned bit(const na_int *a,size_t i){return i/32<a->n?(a->v[i/32]>>(i%32))&1u:0;}
static bool below(const na_int *a,size_t k){for(size_t i=0;i<k/32 && i<a->n;i++)if(a->v[i])return true;return k%32 && k/32<a->n && (a->v[k/32]&((UINT32_C(1)<<(k%32))-1));}
vmar_na_status na_round(const na_int *a,double *out){if(!a->n){*out=0;return VMAR_NA_OK;}size_t top=32*(a->n-1);uint32_t z=a->v[a->n-1];while(z>>=1)top++;size_t shift=top>1126?top-52:1074;uint64_t m=0;for(unsigned i=0;i<53;i++)m|=(uint64_t)bit(a,shift+i)<<i;if(bit(a,shift-1)&&(below(a,shift-1)||(m&1)))m++;if(m==(UINT64_C(1)<<53)){m>>=1;shift++;}if(shift>3119)return VMAR_NA_ERR_RANGE;uint64_t b=m;if(m>=(UINT64_C(1)<<52)){uint64_t e=shift-1074+1;if(e>=2047)return VMAR_NA_ERR_RANGE;b=(e<<52)|(m&UINT64_C(0xfffffffffffff));}*out=val(b|(a->sign<0?UINT64_C(1)<<63:0));return VMAR_NA_OK;}
/* Compare exact square of a positive binary64 candidate with the sum. */
static na_int square(uint64_t b){uint64_t m;unsigned s;decode(b,&m,&s);return prod(m,m,2*s,1);}
static na_int times4(const na_int *a){na_int r={0};uint64_t c=0;for(size_t i=0;i<a->n;i++){uint64_t z=((uint64_t)a->v[i]<<2)|c;r.v[i]=(uint32_t)z;c=z>>32;}r.n=a->n;if(c)r.v[r.n++]=(uint32_t)c;r.sign=a->sign;return r;}
vmar_na_status na_sqrt(const na_int *a,double *out){if(!a->n){*out=0;return VMAR_NA_OK;}const uint64_t max=UINT64_C(0x7fefffffffffffff);uint64_t lo=0,hi=max;while(lo<hi){uint64_t mid=lo+(hi-lo+1)/2;na_int p=square(mid);if(cmp(&p,a)<=0)lo=mid;else hi=mid-1;}uint64_t m,n;unsigned s,t;decode(lo,&m,&s);if(lo==max){n=UINT64_C(1)<<52;t=2046;}else decode(lo+1,&n,&t);na_int p=prod(m,m,2*s,1),q=prod(n,n,2*t,1),r=prod(m,n,s+t+1,1);addmag(&p,&q);addmag(&p,&r);na_int four=times4(a);int c=cmp(&four,&p);if(c>0||(c==0&&(lo&1))){if(lo==max)return VMAR_NA_ERR_RANGE;lo++;}*out=val(lo);return VMAR_NA_OK;}
