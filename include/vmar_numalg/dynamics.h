#ifndef VMAR_NA_DYNAMICS_H
#define VMAR_NA_DYNAMICS_H
#include "workspace.h"
typedef enum { VMAR_NAH_SCHUR=1, VMAR_NAH_EXPM, VMAR_NAH_SYLC, VMAR_NAH_SYLD,
 VMAR_NAH_LYAPC, VMAR_NAH_LYAPD, VMAR_NAH_CARE, VMAR_NAH_DARE } vmar_nah_op;
/* Row-major blocks. Sizes: input, output (includes 6 diagnostics), real work, index work.
   Schur A -> Q,T,wr,wi. Exp A -> E. Sylvester A,B,C -> X.
   Lyapunov A,C -> X. Riccati A,B,Q,R -> X,K (feedback u=-Kx).
   Tail: iterations, squarings, residual, orthogonality, local pivot ratio, stability margin. */
vmar_na_status vmar_nah_layout(vmar_nah_op op,size_t n,size_t m,size_t sizes[4]);
vmar_na_status vmar_nah_run(vmar_nah_op op,size_t n,size_t m,size_t budget,
 const double *input,size_t ni,double *output,size_t no,vmar_na_work work);
/* request: 10000, op, n, m, budget, ni, no */
void vmar_nah_ffi_v1(const int32_t request[7],const double *input,double *output,int32_t *status);
#endif
