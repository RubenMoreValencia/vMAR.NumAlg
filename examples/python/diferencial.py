from vmar_numalg import NumAlg
na=NumAlg();ad=na.differential()
# Value plus two independent directions (rows of the tangent block).
v,t=ad.unary('sin',[.5,1.],[[1,0],[0,1]])
print('sin:',v,'tangents:',t)
A=[[2,1],[1,3]];B=[[1],[2]]
print('dual solve (value, tangent):',ad.solve(A,[[[1,0],[0,1]]],B,[[[0],[0]]]))
print('QR:',ad.qr([[1,10],[2,3],[3,4]],diagnostics=True))
print('workspace:',ad.layout('solve_dual',128,128,4))
for dom in ('complex','dual','split'):
    c=na.structured(dom);a=c.pair([[2]],[[3]]);b=c.pair([[1]],[[-2]])
    print(dom,c.gemm(a,b),c.divide(a,b))
