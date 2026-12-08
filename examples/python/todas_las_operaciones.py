"""Demostración de las 44 operaciones de vMAR.NumAlg 1.0.0.
Instalar el wheel y configurar VMAR_NUMALG_LIBRARY_PATH antes de ejecutar.
Los resultados se obtienen exclusivamente de la biblioteca C23 instalada.
"""
from pprint import pprint
import math
from vmar_numalg import NumAlg, OPERATIONS

na = NumAlg()
resultados = {}

def mostrar(nombre, resultado):
    resultados[nombre] = resultado
    print(f"\n{nombre}")
    pprint(resultado)
    return resultado

x, y = [3, -4], [1, 2]
A = [[1, 2, 3], [4, 5, 6]]
B = [[1, 2], [0, 1], [-1, 0]]
T = [[2, 0], [1, 3]]
P = [[0, 2], [1, 3]]
D = [[1, 0], [1, 1], [1, 2]]
S = [[4, 2], [2, 3]]
H = [[4, 1], [1, 3]]
J = [[1, 1, 0], [0, 0, 2]]
K = na.lu(H)
U = na.svd([[1, 0, 0], [0, 0.01, 0], [0, 0, 0.0001]])

# Bloque A
mostrar("workspace_required", na.workspace_required(2, 3))
mostrar("dot", na.dot([1e16, 1, -1e16], [1, 1, 1]))
mostrar("norm_l1", na.norm_l1(x))
mostrar("norm_l2", na.norm_l2(x))
mostrar("norm_linf", na.norm_linf(x))
mostrar("distance_l2", na.distance_l2([1, 2], [4, 6]))
mostrar("copy_vec", na.copy_vec(x))
mostrar("scale_vec", na.scale_vec(2, x))
mostrar("add_vec", na.add_vec(x, y))
mostrar("sub_vec", na.sub_vec(x, y))
mostrar("axpy", na.axpy(2, x, y))
mostrar("norm_frobenius", na.norm_frobenius(A))
mostrar("copy_mat", na.copy_mat(A))
mostrar("transpose", na.transpose(A))
mostrar("scale_mat", na.scale_mat(2, A))
mostrar("add_mat", na.add_mat(A, A))
mostrar("sub_mat", na.sub_mat(A, A))
mostrar("outer", na.outer([1, 2], [3, 4, 5]))
mostrar("gemv", na.gemv(A, [2, 0, -1]))
mostrar("gemm", na.gemm(A, B))

# Bloque B
mostrar("linear_workspace_required", na.linear_workspace_required(2, 3, 2))
mostrar("tri_solve", na.tri_solve(T, [4, 8]))
F = mostrar("lu", na.lu(P))
mostrar("lu_solve", na.lu_solve(F, [4, 7]))
G = mostrar("qrcp", na.qrcp(D))
mostrar("qr_form_q", na.qr_form_q(G))
mostrar("qr_rank", na.qr_rank(G))
L = mostrar("cholesky", na.cholesky(S))
mostrar("cholesky_solve", na.cholesky_solve(L, [8, 8]))
mostrar("qr_lstsq", na.qr_lstsq(G, [1, 2, 2]))
mostrar("qr_project", na.qr_project(G, [1, 2, 2]))
mostrar("lu_logdet", na.lu_logdet(F))
mostrar("lu_rcond_inf", na.lu_rcond_inf(P, F))
mostrar("solution_quality", na.solution_quality(P, [1, 2], [4, 7]))
mostrar("lu_refine", na.lu_refine(H, K, [6, 7], [0, 0]))

# Bloque C
mostrar("spectral_workspace_required", na.spectral_workspace_required(2, 3, 2))
mostrar("eigh", na.eigh([[4, 3], [3, 10]]))
V = mostrar("svd", na.svd(J))
mostrar("rank", na.rank([1, 1e-8, 1e-12], atol=1e-10, rtol=0))
mostrar("pinv", na.pinv(V))
mostrar("lstsq", na.lstsq(V, [2, 4]))
mostrar("project", na.project(V, [1, -1, 0], space="right_null"))
mostrar("basis", na.basis(V, space="right_null"))
mostrar("tikhonov", na.tikhonov(U, [1, 0.01, 0.0011], 0.001))

# Verificaciones de lectura, sin reemplazar el banco formal de pruebas.
assert set(resultados) == set(OPERATIONS)
assert resultados["dot"] == 1.0 and resultados["norm_l2"] == 5.0
assert resultados["gemm"] == [[-2, 4], [-2, 13]]
assert resultados["rank"]["rank"] == 2
assert all(math.isclose(v[0], e, rel_tol=1e-12, abs_tol=1e-12)
           for v, e in zip(resultados["lstsq"], [1, 1, 2]))
assert resultados["lu_refine"]["quality"]["eta_inf"] == 0.0
print("\n44/44 operaciones ejecutadas; verificaciones de ejemplo PASS.")
