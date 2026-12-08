/* Native C23 quickstart; link against the separately installed engine. */
#include <stdio.h>
#include <stdlib.h>
#include <vmar_numalg/numalg.h>
#define V(a,n) ((vmar_na_vec){a,n,1,n})
#define M(a,m,n) ((vmar_na_mat){a,m,n,n,1,(m)*(n)})
#define MO(a,m,n) ((vmar_na_mat_mut){a,m,n,n,1,(m)*(n)})
static void check(vmar_na_status st) {
    if (st != VMAR_NA_OK) { fprintf(stderr,"NumAlg status %d\n", (int)st); exit(EXIT_FAILURE); }
}
int main(void) {
    const double u[] = {1e16,1,-1e16}, v[] = {1,1,1};
    double dot;
    check(vmar_na_dot(V(u,3), V(v,3), &dot));
    printf("dot = %.17g\n",dot);
    const double a[] = {4,1,1,3}, b[] = {7,-1};
    double lu[4], x[2]; size_t perm[2], nd, ni;
    check(vmar_nab_workspace_required(2,2,1,&nd,&ni));
    double *wd = malloc(nd*sizeof *wd);
    size_t *wi = malloc(ni*sizeof *wi);
    if (!wd || !wi) { free(wd); free(wi); return EXIT_FAILURE; }
    vmar_na_work w = {{wd,nd},wi,ni};
    check(vmar_nab_lu(M(a,2,2),MO(lu,2,2),(vmar_na_perm_mut){perm,2,2},w));
    check(vmar_nab_lu_solve(M(lu,2,2),(vmar_na_perm){perm,2,2},M(b,2,1),MO(x,2,1),w));
    vmar_na_quality q;
    check(vmar_nab_solution_quality(M(a,2,2),V(x,2),V(b,2),&q,w));
    printf("x = (%.17g, %.17g); eta_inf = %.17g; available = %u\n",x[0],x[1],q.eta_inf,(unsigned)q.available);
    free(wd); free(wi);
    return (dot == 1 && x[0] == 2 && x[1] == -1 && q.eta_inf == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
