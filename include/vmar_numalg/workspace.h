#ifndef VMAR_NUMALG_WORKSPACE_H
#define VMAR_NUMALG_WORKSPACE_H
/* MP-F2-A-HF1 + B + C: contrato operativo candidato, sin ABI estable. */
#include "types.h"
#include "status.h"
typedef struct { double *data; size_t capacity; } vmar_na_workspace;
typedef struct { vmar_na_workspace real; size_t *index; size_t index_capacity; } vmar_na_work;
vmar_na_status vmar_na_workspace_required(size_t rows, size_t cols, size_t *doubles);
vmar_na_status vmar_nab_workspace_required(size_t m,size_t n,size_t p,size_t *doubles,size_t *indices);
vmar_na_status vmar_nac_workspace_required(size_t m,size_t n,size_t p,size_t *doubles,size_t *indices);
#endif
