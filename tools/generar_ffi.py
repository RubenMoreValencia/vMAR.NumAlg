from pathlib import Path
import csv,json,os
os.chdir(Path(__file__).resolve().parents[1])
# name, dims, a,b,c,d,e,params,out, family, workspace p, code
ops=[]
def add(name,dims,slots,params,out,family,code,wp='1'):
    ops.append(dict(id=len(ops)+1,name=name,dims=dims,slots=slots+["0"]*(5-len(slots)),params=params,out=out,family=family,wp=wp,code=code))
add('workspace_required','mn',[],0,'1','A','st=vmar_na_workspace_required(m,n,&wd); if(!st)o[0]=(double)wd;')
for name in ['dot','norm_l1','norm_l2','norm_linf','distance_l2']:
    two=name in ['dot','distance_l2']; add(name,'m',['m']* (2 if two else 1),0,'1','A',f'st=vmar_na_{name}(V(a,m),'+('V(b,m),' if two else '')+'o);')
for name in ['copy_vec','scale_vec','add_vec','sub_vec','axpy']:
    two=name in ['add_vec','sub_vec','axpy']; scalar=name in ['scale_vec','axpy'];add(name,'m',['m']*(2 if two else 1),int(scalar),'m','A',f'st=vmar_na_{name}('+('params[0],' if scalar else '')+'V(a,m),'+('V(b,m),' if two else '')+'VO(o,m),w.real);')
add('norm_frobenius','mn',['mn'],0,'1','A','st=vmar_na_norm_frobenius(M(a,m,n),o);')
for name in ['copy_mat','transpose','scale_mat','add_mat','sub_mat']:
    two=name in ['add_mat','sub_mat']; scalar=name=='scale_mat'; outshape='n,m' if name=='transpose' else 'm,n';add(name,'mn',['mn']*(2 if two else 1),int(scalar),'mn','A',f'st=vmar_na_{name}('+('params[0],' if scalar else '')+'M(a,m,n),'+('M(b,m,n),' if two else '')+f'MO(o,{outshape}),w.real);')
add('outer','mn',['m','n'],0,'mn','A','st=vmar_na_outer(V(a,m),V(b,n),MO(o,m,n),w.real);')
add('gemv','mn',['mn','n'],0,'m','A','st=vmar_na_gemv(M(a,m,n),V(b,n),VO(o,m),w.real);')
add('gemm','mnp',['mn','np'],0,'mp','A','st=vmar_na_gemm(M(a,m,n),M(b,n,p),MO(o,m,p),w.real);',wp='p')
add('linear_workspace_required','mnp',[],0,'2','B','st=vmar_nab_workspace_required(m,n,p,&wd,&wi); if(!st){o[0]=(double)wd;o[1]=(double)wi;}',wp='p')
add('tri_solve','sqp',['mn','mp'],3,'mp','B','if(!flag(params[0])||!flag(params[1])||!flag(params[2])){st=1;break;} st=vmar_nab_tri_solve(M(a,m,n),(vmar_na_triangle)params[0],(int)params[1],(vmar_na_transpose_mode)params[2],M(b,m,p),MO(o,m,p),w);',wp='p')
add('lu','sq',['mn'],0,'mn+m','B','st=vmar_nab_lu(M(a,m,n),MO(o,m,n),PO(perm,m),w); if(!st) for(size_t j=0;j<m;j++)o[mn+j]=(double)perm[j];')
add('lu_solve','sqp',['mn','m','mp'],0,'mp','B','if(!decode_perm(b,m,perm)){st=1;break;} st=vmar_nab_lu_solve(M(a,m,n),P(perm,m),M(c,m,p),MO(o,m,p),w);',wp='p')
add('qrcp','mn',['mn'],0,'mn+k+n','B','st=vmar_nab_qrcp(M(a,m,n),MO(o,m,n),VO(o+mn,k),PO(perm,n),w); if(!st)for(size_t j=0;j<n;j++)o[mn+k+j]=(double)perm[j];')
add('qr_form_q','mn',['mn','k'],0,'mk','B','st=vmar_nab_qr_form_q(M(a,m,n),V(b,k),MO(o,m,k),w);')
add('qr_rank','mn',['mn'],2,'2','B','st=vmar_nab_qr_rank(M(a,m,n),policy,&rank); if(!st)rankout(o,rank);')
add('cholesky','sq',['mn'],0,'mn','B','st=vmar_nab_cholesky(M(a,m,n),MO(o,m,n),w);')
add('cholesky_solve','sqp',['mn','mp'],0,'mp','B','st=vmar_nab_cholesky_solve(M(a,m,n),M(b,m,p),MO(o,m,p),w);',wp='p')
add('qr_lstsq','mnp',['mn','k','n','mp'],2,'np','B','if(!decode_perm(c,n,perm)){st=1;break;} st=vmar_nab_lstsq(M(a,m,n),V(b,k),P(perm,n),policy,M(d,m,p),MO(o,n,p),w);',wp='p')
add('qr_project','mnp',['mn','k','mp'],2,'mp','B','st=vmar_nab_project(M(a,m,n),V(b,k),policy,M(c,m,p),MO(o,m,p),w);',wp='p')
add('lu_logdet','sq',['mn','m'],0,'2','B','if(!decode_perm(b,m,perm)){st=1;break;} st=vmar_nab_lu_logdet(M(a,m,n),P(perm,m),&det,w); if(!st){o[0]=det.sign;o[1]=det.logabs;}')
add('lu_rcond_inf','sq',['mn','mn','m'],0,'1','B','if(!decode_perm(c,m,perm)){st=1;break;} st=vmar_nab_lu_rcond_inf(M(a,m,n),M(b,m,n),P(perm,m),o,w);')
add('solution_quality','mn',['mn','n','m'],0,'6','B','st=vmar_nab_solution_quality(M(a,m,n),V(b,n),V(c,m),&quality,w); if(!st)qualityout(o,quality);')
add('lu_refine','sq',['mn','mn','m','m','m'],3,'m+6','B','if(!decode_perm(c,m,perm)||!count(params[2])){st=1;break;} st=vmar_nab_lu_refine(M(a,m,n),M(b,m,n),P(perm,m),V(d,m),V(e,m),(vmar_na_refine_config){params[0],params[1],(size_t)params[2]},VO(o,m),&quality,w); if(!st)qualityout(o+m,quality);')
add('spectral_workspace_required','mnp',[],0,'2','C','st=vmar_nac_workspace_required(m,n,p,&wd,&wi); if(!st){o[0]=(double)wd;o[1]=(double)wi;}',wp='p')
add('eigh','sq',['mn'],2,'m+mn+8','C','if(!count(params[1])){st=1;break;} st=vmar_nac_eigh(M(a,m,n),(vmar_na_spectral_config){params[0],(size_t)params[1]},VO(o,m),MO(o+m,m,n),&spectral,w); if(!st)spectralout(o+m+mn,spectral);')
add('svd','mn',['mn'],2,'mk+k+kn+8','C','if(!count(params[1])){st=1;break;} st=vmar_nac_svd(M(a,m,n),(vmar_na_spectral_config){params[0],(size_t)params[1]},MO(o,m,k),VO(o+mk,k),MO(o+mk+k,k,n),&spectral,w); if(!st)spectralout(o+mk+k+kn,spectral);')
add('rank','m',['m'],2,'2','C','st=vmar_nac_rank(V(a,m),policy,&rank); if(!st)rankout(o,rank);')
add('pinv','mn',['mk','k','kn'],2,'mn','C','st=vmar_nac_pinv(M(a,m,k),V(b,k),M(c,k,n),policy,MO(o,n,m),w);')
add('lstsq','mnp',['mk','k','kn','mp'],2,'np','C','st=vmar_nac_lstsq(M(a,m,k),V(b,k),M(c,k,n),policy,M(d,m,p),MO(o,n,p),w);',wp='p')
# ambient determined by separate op request p? layout needs space before inputs. encode space in params? input size cannot derive space. use p and pad RHS to max(m,n)? prefer space as request fifth integer. change request to 5.
add('project','mnp',['mk','k','kn','hp'],2,'hp','C','st=vmar_nac_project(M(a,m,k),V(b,k),M(c,k,n),policy,(vmar_na_space)space,M(d,h,p),MO(o,h,p),w);',wp='p')
add('basis','mn',['mk','k','kn'],2,'hh','C','st=vmar_nac_basis(M(a,m,k),V(b,k),M(c,k,n),policy,(vmar_na_space)space,MO(o,h,h),w);')
add('tikhonov','mnp',['mk','k','kn','mp'],1,'np','C','st=vmar_nac_tikhonov(M(a,m,k),V(b,k),M(c,k,n),params[0],M(d,m,p),MO(o,n,p),w);',wp='p')
assert len(ops)==44
# The catalogue and switch tables are the generated protocol definition.
root=Path('.')
# C cases for layout, native work counts for operations. Limit count <= 256MiB incl all temp and data; query no allocation.
layout=[]; run=[]
for op in ops:
    i=op['id']; cond=[]
    if op['dims']=='m': cond+=['n!=1','p!=1']
    elif op['dims'] in ['mn','sq']:cond+=['p!=1']
    if op['dims'].startswith('sq'):cond+=['m!=n']
    if op['name'] not in ['project','basis']:cond+=['space!=0']
    else:cond+=['space<0','space>3']
    vals=op['slots']+[str(op['params']),op['out']]
    family=op['family']; name=op['name']; wcall=''
    if family=='A':
        if name=='workspace_required':wcall='st=vmar_na_workspace_required(m,n,&wd);'
        elif name not in ['dot','norm_l1','norm_l2','norm_linf','distance_l2','norm_frobenius']:wcall='wd=(size_t)z[6];'
    elif name not in ['qr_rank','rank']:
        prefix='nab' if family=='B' else 'nac';wcall=f'st=vmar_{prefix}_workspace_required(m,n,{op["wp"]},&wd,&wi);'
    # perm only operations actually using them
    pc='n' if name in ['qrcp','qr_lstsq'] else 'm' if name in ['lu','lu_solve','lu_logdet','lu_rcond_inf','lu_refine'] else '0'
    layout.append(f'case {i}: /* {name} */\n    if ({"||".join(cond) or "0"}) return VMAR_NA_ERR_DIMENSION;\n    SET({",".join(vals)}); {wcall} pc={pc}; break;')
    run.append(f'case {i}: /* {name} */\n    {op["code"]} break;')
(root/'src/ffi_layout.inc').write_text('\n'.join(layout)+'\n')
(root/'src/ffi_run.inc').write_text('\n'.join(run)+'\n')
with (root/'docs/FFI_OPERATIONS.csv').open('w',newline='') as f:
    w=csv.writer(f);w.writerow(['id','name','dims','a','b','c','d','e','params_count','out_length','family','workspace_p']);w.writerows([[o['id'],o['name'],o['dims'],*o['slots'],o['params'],o['out'],o['family'],o['wp']] for o in ops])

(root/'bindings/python/src/vmar_numalg/_ops.py').write_text('# Stable candidate identifiers for FFI v1.\nOPERATIONS = '+repr({o['name']:o['id'] for o in ops})+'\n')
(root/'bindings/R/R/operaciones.R').write_text('# Identificadores del protocolo candidato FFI v1.\n.operaciones <- c('+',\n    '.join(f'{o["name"]} = {o["id"]}L' for o in ops)+')\n')
