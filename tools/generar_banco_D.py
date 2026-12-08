"""Create a sealed IEEE-754 input bank and an independent direct-API C consumer.
The direct calls are authored here separately from the FFI dispatcher.
No expected outputs are derived from the FFI itself.
"""
import csv,math,struct
from pathlib import Path
root=Path(__file__).resolve().parents[1]
cases=[]
def add(id,op,m,n,p,slots,params,count,direct,space=0):
    cases.append(dict(id=id,op=op,m=m,n=n,p=p,space=space,slots=slots+[[]]*(5-len(slots))+[params],count=count,direct=direct))
# direct native C23 operations, with explicit shapes and native types.
add('D01',1,2,3,1,[],[],1,'GO(vmar_na_workspace_required(2,3,&nd)); expected[0]=(double)nd;')
add('D02',2,3,1,1,[[1e16,1,-1e16],[1,1,1]],[],1,'GO(vmar_na_dot(V(a,3),V(b,3),expected));')
add('D03',3,2,1,1,[[-3,4]],[],1,'GO(vmar_na_norm_l1(V(a,2),expected));')
add('D04',4,2,1,1,[[3,4]],[],1,'GO(vmar_na_norm_l2(V(a,2),expected));')
add('D05',5,2,1,1,[[-3,4]],[],1,'GO(vmar_na_norm_linf(V(a,2),expected));')
add('D06',6,2,1,1,[[1,2],[4,6]],[],1,'GO(vmar_na_distance_l2(V(a,2),V(b,2),expected));')
add('D07',7,2,1,1,[[-0.0,3]],[],2,'GO(vmar_na_copy_vec(V(a,2),VO(expected,2),W.real));')
add('D08',8,2,1,1,[[3,-4]],[2],2,'GO(vmar_na_scale_vec(2,V(a,2),VO(expected,2),W.real));')
add('D09',9,2,1,1,[[3,-4],[1,2]],[],2,'GO(vmar_na_add_vec(V(a,2),V(b,2),VO(expected,2),W.real));')
add('D10',10,2,1,1,[[3,-4],[1,2]],[],2,'GO(vmar_na_sub_vec(V(a,2),V(b,2),VO(expected,2),W.real));')
add('D11',11,2,1,1,[[3,-4],[1,2]],[2],2,'GO(vmar_na_axpy(2,V(a,2),V(b,2),VO(expected,2),W.real));')
mat=[1,2,3,4,5,6]
add('D12',12,2,3,1,[mat],[],1,'GO(vmar_na_norm_frobenius(M(a,2,3),expected));')
add('D13',13,2,3,1,[mat],[],6,'GO(vmar_na_copy_mat(M(a,2,3),MO(expected,2,3),W.real));')
add('D14',14,2,3,1,[mat],[],6,'GO(vmar_na_transpose(M(a,2,3),MO(expected,3,2),W.real));')
add('D15',15,2,3,1,[mat],[2],6,'GO(vmar_na_scale_mat(2,M(a,2,3),MO(expected,2,3),W.real));')
add('D16',16,2,3,1,[mat,[2]*6],[],6,'GO(vmar_na_add_mat(M(a,2,3),M(b,2,3),MO(expected,2,3),W.real));')
add('D17',17,2,3,1,[mat,[2]*6],[],6,'GO(vmar_na_sub_mat(M(a,2,3),M(b,2,3),MO(expected,2,3),W.real));')
add('D18',18,2,3,1,[[1,2],[3,4,5]],[],6,'GO(vmar_na_outer(V(a,2),V(b,3),MO(expected,2,3),W.real));')
add('D19',19,2,3,1,[mat,[2,0,-1]],[],2,'GO(vmar_na_gemv(M(a,2,3),V(b,3),VO(expected,2),W.real));')
add('D20',20,2,3,2,[mat,[1,2,0,1,-1,0]],[],4,'GO(vmar_na_gemm(M(a,2,3),M(b,3,2),MO(expected,2,2),W.real));')
add('D21',21,2,3,2,[],[],2,'GO(vmar_nab_workspace_required(2,3,2,&nd,&ni));expected[0]=(double)nd;expected[1]=(double)ni;')
add('D22',22,2,2,2,[[2,float("nan"),1,3],[4,6,8,9]],[0,0,0],4,'GO(vmar_nab_tri_solve(M(a,2,2),VMAR_NA_LOWER,0,VMAR_NA_NO_TRANS,M(b,2,2),MO(expected,2,2),W));')
pa=[0,2,1,3];lu=[1,3,0,2];perm=[1,0]
add('D23',23,2,2,1,[pa],[],6,'GO(vmar_nab_lu(M(a,2,2),MO(expected,2,2),PO(pr,2),W));expected[4]=(double)pr[0];expected[5]=(double)pr[1];')
add('D24',24,2,2,2,[lu,perm,[4,6,7,9]],[],4,'pr[0]=1;pr[1]=0;GO(vmar_nab_lu_solve(M(a,2,2),P(pr,2),M(c,2,2),MO(expected,2,2),W));')
add('D25',25,3,2,1,[[1,0,1,1,1,2]],[],10,'GO(vmar_nab_qrcp(M(a,3,2),MO(expected,3,2),VO(expected+6,2),PO(pr,2),W));expected[8]=(double)pr[0];expected[9]=(double)pr[1];')
qr=[2,0,0,1,0,0];tau=[0,0];p0=[0,1]
add('D26',26,3,2,1,[qr,tau],[],6,'GO(vmar_nab_qr_form_q(M(a,3,2),V(b,2),MO(expected,3,2),W));')
add('D27',27,2,2,1,[[2,0,0,1e-16]],[0,1e-14],2,'GO(vmar_nab_qr_rank(M(a,2,2),POL,&rk));putrank(expected,rk);')
add('D28',28,2,2,1,[[4,2,2,3]],[],4,'GO(vmar_nab_cholesky(M(a,2,2),MO(expected,2,2),W));')
add('D29',29,2,2,1,[[2,0,1,math.sqrt(2)],[8,8]],[],2,'GO(vmar_nab_cholesky_solve(M(a,2,2),M(b,2,1),MO(expected,2,1),W));')
add('D30',30,3,2,1,[qr,tau,p0,[4,3,5]],[0,1e-14],2,'pr[0]=0;pr[1]=1;GO(vmar_nab_lstsq(M(a,3,2),V(b,2),P(pr,2),POL,M(d,3,1),MO(expected,2,1),W));')
add('D31',31,3,2,2,[qr,tau,[4,1,3,2,5,3]],[0,1e-14],6,'GO(vmar_nab_project(M(a,3,2),V(b,2),POL,M(c,3,2),MO(expected,3,2),W));')
add('D32',32,2,2,1,[lu,perm],[],2,'pr[0]=1;pr[1]=0;GO(vmar_nab_lu_logdet(M(a,2,2),P(pr,2),&det,W));expected[0]=det.sign;expected[1]=det.logabs;')
add('D33',33,2,2,1,[pa,lu,perm],[],1,'pr[0]=1;pr[1]=0;GO(vmar_nab_lu_rcond_inf(M(a,2,2),M(b,2,2),P(pr,2),expected,W));')
tiny=float.fromhex('0x1p-1074')
add('D34',34,1,1,1,[[tiny],[.5],[0]],[],6,'GO(vmar_nab_solution_quality(M(a,1,1),V(b,1),V(c,1),&qual,W));putquality(expected,qual);')
add('D35',35,2,2,1,[[4,1,1,3],[4,1,.25,2.75],p0,[6,7],[0,0]],[0,0,4],8,'pr[0]=0;pr[1]=1;GO(vmar_nab_lu_refine(M(a,2,2),M(b,2,2),P(pr,2),V(d,2),V(e,2),(vmar_na_refine_config){0,0,4},VO(expected,2),&qual,W));putquality(expected+2,qual);')
add('D36',36,2,3,2,[],[],2,'GO(vmar_nac_workspace_required(2,3,2,&nd,&ni));expected[0]=(double)nd;expected[1]=(double)ni;')
add('D37',37,2,2,1,[[4,3,3,10]],[8*2**-53,100],14,'GO(vmar_nac_eigh(M(a,2,2),CFG,VO(expected,2),MO(expected+2,2,2),&spec,W));putspec(expected+6,spec);')
add('D38',38,3,2,1,[[1,2,2,4,3,6]],[8*2**-53,100],20,'GO(vmar_nac_svd(M(a,3,2),CFG,MO(expected,3,2),VO(expected+6,2),MO(expected+8,2,2),&spec,W));putspec(expected+12,spec);')
add('D39',39,2,1,1,[[1+2**-52,1]],[0,1-2**-52],2,'GO(vmar_nac_rank(V(a,2),(vmar_na_rank_policy){0,1-0x1p-52},&rk));putrank(expected,rk);')
U=[1,0,0,1,0,0];I=[1,0,0,1];S=[2,1];Vt=[1,0,0,0,1,0]
add('D40',40,3,2,1,[U,S,I],[0,1e-14],6,'GO(vmar_nac_pinv(M(a,3,2),V(b,2),M(c,2,2),POL,MO(expected,2,3),W));')
add('D41',41,2,3,2,[I,S,Vt,[4,6,3,5]],[0,1e-14],6,'GO(vmar_nac_lstsq(M(a,2,2),V(b,2),M(c,2,3),POL,M(d,2,2),MO(expected,3,2),W));')
add('D42',42,2,3,2,[I,S,Vt,[1,4,2,5,3,6]],[0,1e-14],6,'GO(vmar_nac_project(M(a,2,2),V(b,2),M(c,2,3),POL,VMAR_NA_RIGHT_NULL,M(d,3,2),MO(expected,3,2),W));',space=3)
add('D43',43,3,2,1,[U,S,I],[0,1e-14],9,'GO(vmar_nac_basis(M(a,3,2),V(b,2),M(c,2,2),POL,VMAR_NA_LEFT_NULL,MO(expected,3,3),W));',space=2)
add('D44',44,1,1,1,[[1],[tiny],[1],[tiny]],[tiny],1,'GO(vmar_nac_tikhonov(M(a,1,1),V(b,1),M(c,1,1),DBL_TRUE_MIN,M(d,1,1),MO(expected,1,1),W));')
# Additional boundary and mapping cases.
add('D45',2,3,1,1,[[2.**600,-2.**600,1],[2.**600,2.**600,1]],[],1,'GO(vmar_na_dot(V(a,3),V(b,3),expected));')
add('D46',38,2,2,1,[[1e200,0,0,1e-200]],[8*2**-53,100],18,'GO(vmar_nac_svd(M(a,2,2),CFG,MO(expected,2,2),VO(expected+4,2),MO(expected+6,2,2),&spec,W));putspec(expected+10,spec);')
add('D47',42,3,2,1,[U,S,I,[4,5,6]],[0,1e-14],3,'GO(vmar_nac_project(M(a,3,2),V(b,2),M(c,2,2),POL,VMAR_NA_COL,M(d,3,1),MO(expected,3,1),W));',space=0)
add('D48',42,2,3,1,[I,S,Vt,[4,5,6]],[0,1e-14],3,'GO(vmar_nac_project(M(a,2,2),V(b,2),M(c,2,3),POL,VMAR_NA_ROW,M(d,3,1),MO(expected,3,1),W));',space=1)
add('D49',42,3,2,1,[U,S,I,[4,5,6]],[0,1e-14],3,'GO(vmar_nac_project(M(a,3,2),V(b,2),M(c,2,2),POL,VMAR_NA_LEFT_NULL,M(d,3,1),MO(expected,3,1),W));',space=2)
add('D50',43,2,3,1,[I,[0,0],Vt],[0,0],9,'GO(vmar_nac_basis(M(a,2,2),V(b,2),M(c,2,3),(vmar_na_rank_policy){0,0},VMAR_NA_RIGHT_NULL,MO(expected,3,3),W));',space=3)
add('D51',22,2,2,1,[[float('nan'),float('nan'),2,float('nan')],[3,4]],[0,1,1],2,'GO(vmar_nab_tri_solve(M(a,2,2),VMAR_NA_LOWER,1,VMAR_NA_TRANS,M(b,2,1),MO(expected,2,1),W));')
add('D52',44,1,1,1,[[1],[float.fromhex('0x1.fffffffffffffp+1023')],[1],[float.fromhex('0x1.fffffffffffffp+1023')]],[float.fromhex('0x1.fffffffffffffp+1023')],1,'GO(vmar_nac_tikhonov(M(a,1,1),V(b,1),M(c,1,1),DBL_MAX,M(d,1,1),MO(expected,1,1),W));')
def bits(x):return struct.pack('>d',x).hex()
def cfloat(x):return 'NAN' if math.isnan(x) else float(x).hex()
path=root/'reference/D/ffi_bank.tsv'
with path.open('w',newline='') as f:
    w=csv.writer(f,delimiter='\t',lineterminator='\n');w.writerow(['id','op','m','n','p','space','a','b','c','d','e','params','out_length']);
    for x in cases:w.writerow([x[t] for t in ('id','op','m','n','p','space')]+[';'.join(map(bits,v)) if v else '-' for v in x['slots']]+[x['count']])
lines=[]
for x in cases:
    lengths=[len(v) for v in x['slots']]+[x['count']]
    lines.append(' { /* '+x['id']+' */')
    lines.append('  const int32_t req[5]={'+','.join(str(x[k]) for k in ('op','m','n','p','space'))+'};')
    for nm,v in zip(('a','b','c','d','e','params'),x['slots']):
        if v:lines.append('  const double '+nm+'[]={'+','.join(map(cfloat,v))+'};')
        else:lines.append('  const double *'+nm+'=NULL;')
    lines.append('  const int32_t sizes[7]={'+','.join(map(str,lengths))+'};')
    lines.append(f'  double expected[{x["count"]}]={{0}},actual[{x["count"]}]={{0}};')
    lines.append('  '+x['direct'])
    lines.append(f'  if(!compare("{x["id"]}",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;')
    lines.append(' }')
(root/'tests/ffi_bank.inc').write_text('\n'.join(lines)+'\n')
print(f'{len(cases)} cases; {sum(x["count"] for x in cases)} values; {len(set(x["op"] for x in cases))} operation IDs')
