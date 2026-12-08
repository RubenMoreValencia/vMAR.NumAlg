# Contratos operacionales A
Se aplica D01_ESPECIFICACION_MAESTRA.md, F01–F06 en alcance A. Vistas prestadas: dimensión y strides estrictamente positivos; capacidad en doubles desde data. No propietarios ni asignación implícita. Índices cero-based. Vistas vectoriales stride; matriciales row_stride y col_stride. Capacidad declarada y max offset checked, detección de colisión por mcd, intervalo activo conservador incluyendo huecos. Caller garantiza punteros válidos, alineados y memoria realmente asignada. Entradas pueden compartir memoria; salida disjunta de entradas, workspace disjunto de todos (intervalo de capacidad completa). Padding no se lee ni escribe. Scalar out requerido y no alias. Estado error conserva todas las salidas, workspace puede modificarse. Entradas activas finitas incluso si alpha=0. Modo nearest-even, binary64 y subnormales activos; se verifica mediante bits y probes volatile; no se restauran flags FP. No usar fast-math.

| Función | Entrada / salida | Workspace externo |
|---|---|---|
| vmar_na_workspace_required | rows,cols positivos → cantidad de doubles, checked bytes | ninguno |
| vmar_na_dot | x,y de igual longitud → scalar | ninguno |
| vmar_na_norm_l1/l2/linf | x → scalar | ninguno |
| vmar_na_distance_l2 | x,y de igual longitud → scalar | ninguno |
| vmar_na_copy_vec/scale_vec | x → y misma longitud | longitud de y |
| vmar_na_add_vec/sub_vec/axpy | x,y → z misma longitud | longitud de z |
| vmar_na_norm_frobenius | matriz → scalar | ninguno |
| vmar_na_copy_mat/scale_mat | A → B misma forma | filas×columnas salida |
| vmar_na_transpose | A m×n → B n×m | mn |
| vmar_na_add_mat/sub_mat | A,B misma forma → C | mn |
| vmar_na_outer | x_m,y_n → C m×n | mn |
| vmar_na_gemv | A m×n,x_n → y_m | m |
| vmar_na_gemm | A m×k,B k×n → C m×n | mn |

Copia y transposición conservan bits (incluido -0). Otras expresiones redondeo único, cero matemático exacto +0, negativo no nulo que redondea a cero -0. ERR_RANGE sólo si resultado redondeado no es finito; no confundir subdesbordamiento redondeado con error. Status 0..14 preservados; A sólo emite 0..8. B/C reservados. El cálculo se realiza en staging antes de commit, padding intacto. Sin hilos internos, sin caché global ni estado mutable compartido; no se promete seguridad frente a modificación concurrente de los buffers por el caller.
