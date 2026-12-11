#include "test_common.h"
/* Workspace ledger plus exact declared capacities, guards and atomicity. */
typedef struct {double a[8192],b[16],c[16];vmar_na_spectral_quality q;} outputs;
static vmar_na_status invoke(int op,outputs *o,vmar_na_work w){
    const double a[]={2,0,0,1,0,0},u[]={1,0,0,1,0,0},s[]={2,1},v[]={1,0,0,1},b[]={2,4,1,2,3,6},e[]={2,1,1,3};
    const vmar_na_rank_policy p={0,1e-14};const vmar_na_spectral_config cfg={8*0x1p-53,100};
    switch(op){
        case 0:return vmar_nac_eigh(M(e,2,2),cfg,VO(o->a,2),MO(o->b,2,2),&o->q,w);
        case 1:return vmar_nac_svd(M(a,3,2),cfg,MO(o->a,3,2),VO(o->b,2),MO(o->c,2,2),&o->q,w);
        case 2:return vmar_nac_pinv(M(u,3,2),V(s,2),M(v,2,2),p,MO(o->a,2,3),w);
        case 3:return vmar_nac_lstsq(M(u,3,2),V(s,2),M(v,2,2),p,M(b,3,2),MO(o->a,2,2),w);
        case 4:return vmar_nac_project(M(u,3,2),V(s,2),M(v,2,2),p,VMAR_NA_LEFT_NULL,M(b,3,2),MO(o->a,3,2),w);
        case 5:return vmar_nac_basis(M(u,3,2),V(s,2),M(v,2,2),p,VMAR_NA_LEFT_NULL,MO(o->a,3,3),w);
        case 6:return vmar_nac_tikhonov(M(u,3,2),V(s,2),M(v,2,2),.1,M(b,3,2),MO(o->a,2,2),w);
        default:return VMAR_NA_ERR_ARGUMENT;
    }
}
int main(void){double real[8192];size_t ix[256];const size_t ledger[]={10,6+4+2+3+4,6+4*2*3,4+4*2*2,6+4*2*2,2*9+3,4+4*2*2};
    for(int op=0;op<7;op++){
        char id[64];size_t m=op==0?2:3,n=2,p=op==3||op==4||op==6?2:1,nd=0,ni=0;
        if(vmar_nac_workspace_required(m,n,p,&nd,&ni)!=VMAR_NA_OK||nd>=8192||ni>=256)return 1;
        for(size_t i=0;i<8192;i++)real[i]=77;
        for(size_t i=0;i<256;i++)ix[i]=77;
        outputs o,old;memset(&o,0x5a,sizeof o);memcpy(&old,&o,sizeof o);
        vmar_na_work w={{real,nd},ix,ni};vmar_na_status st=invoke(op,&o,w);
        int guard=1;for(size_t i=ledger[op];i<8192;i++)if(real[i]!=77)guard=0;for(size_t i=0;i<256;i++)if(ix[i]!=77)guard=0;
        snprintf(id,sizeof id,"CWS%d-exact",op);TEST(id,st==VMAR_NA_OK&&guard);
        memcpy(&o,&old,sizeof o);w.real.capacity=nd-1;snprintf(id,sizeof id,"CWS%d-real-short",op);TEST(id,invoke(op,&o,w)==VMAR_NA_ERR_WORKSPACE&&memcmp(&o,&old,sizeof o)==0);
        w.real.capacity=nd;w.index_capacity=ni-1;snprintf(id,sizeof id,"CWS%d-index-short",op);TEST(id,invoke(op,&o,w)==VMAR_NA_ERR_WORKSPACE&&memcmp(&o,&old,sizeof o)==0);
        /* Output backing storage is large enough for the declared overlapping workspace. */
        w.index_capacity=ni;w.real.data=o.a;snprintf(id,sizeof id,"CWS%d-alias",op);TEST(id,invoke(op,&o,w)==VMAR_NA_ERR_ALIAS&&memcmp(&o,&old,sizeof o)==0);
    }
    return finish();
}
