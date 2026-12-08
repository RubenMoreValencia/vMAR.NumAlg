/* Differential verification of the private accumulator after every update. */
#include "exact.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
void na_base_product(na_int*,double,double,int);
vmar_na_status na_base_round(const na_int*,double*);
vmar_na_status na_base_sqrt(const na_int*,double*);
static uint64_t rng=UINT64_C(2026120704);
static uint64_t next(void){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return rng;}
static double value(uint64_t u){double x;if(((u>>52)&2047)==2047)u^=UINT64_C(1)<<52;memcpy(&x,&u,8);return x;}
static void require(int ok,size_t i,size_t j){if(!ok){fprintf(stderr,"exact equivalence failed at %zu:%zu\n",i,j);exit(1);}}
int main(void){size_t count=0,rounds=0,roots=0;for(size_t i=0;i<4096;i++){na_int a={0},b={0};double oldx=0,oldy=0;int oldsign=1;for(size_t j=0;j<64;j++){double x=value(next()),y=value(next());int sg=(next()&1)?1:-1;if(j%8==1){x=oldx;y=oldy;sg=-oldsign;}else if(j%8==2){x=0;y=oldy;}else if(j%8==3){x=value(UINT64_C(1));y=value(UINT64_C(1));}else if(j%8==4){x=value(UINT64_C(0x7fefffffffffffff));y=x;}if(i%4==0){x=value(next()&UINT64_C(0x7fffffffffffffff));y=x;sg=1;}na_product(&a,x,y,sg);na_base_product(&b,x,y,sg);require(a.n==b.n&&a.sign==b.sign&&memcmp(a.v,b.v,a.n*sizeof(uint32_t))==0,i,j);oldx=x;oldy=y;oldsign=sg;count++;}double x=77,y=77;vmar_na_status s=na_round(&a,&x),t=na_base_round(&b,&y);require(s==t&&memcmp(&x,&y,8)==0,i,64);rounds++;if(a.sign>=0){x=y=77;s=na_sqrt(&a,&x);t=na_base_sqrt(&b,&y);require(s==t&&memcmp(&x,&y,8)==0,i,65);roots++;}}printf("%zu/%zu PASS: exact accumulator transitions; %zu round comparisons; %zu square-root comparisons\n",count,count,rounds,roots);return 0;}
