# Contratos operacionales MP-F2-C · 0.3.0-dev
Rubén Alexander More Valencia · Filosofía DSNeuralRNAS. Fuente rectora: MP-F1-Final D01/D04, NA-F1-C y API consolidada. Las 44 firmas se verifican contra la especificación original. No se declara ABI estable.

## Operaciones
| Función `vmar_nac_*` | Formas y responsabilidad |
|---|---|
| workspace_required | m,n,p positivos; devuelve doubles y size_t; overflow de todos los productos/sumas/bytes, salidas no superpuestas. |
| eigh | A n×n simétrica real; w n ascendente; Q n×n; calidad obligatoria. |
| svd | A m×n; k=min(m,n); U m×k, sigma k descendente no negativa, Vt k×n. SVD económica sin truncamiento por política. |
| rank | sigma finita no negativa, orden descendente; atol,rtol finitos no negativos. tau=max(atol,rtol*sigma[0]), comparación diádica exacta y umbral RN64. |
| pinv | Factores económicos; Z n×m del modelo retenido A_r. Consulta workspace con p=1. |
| lstsq | B m×p; X n×p; norma mínima del modelo retenido; no forma inversa explícita. |
| project | B d×p; Y d×p, d=m para columna/núcleo izquierdo, d=n para fila/núcleo derecho. |
| basis | d×d, primeras r o d−r columnas activas; restantes ceros lógicos explícitos. |
| tikhonov | B m×p; X n×p; lambda>0 finito; todas las sigma, no truncamiento oculto. |

## Ejecución y diagnósticos
- Vistas positivas inyectivas, capacidad en elementos, strides en elementos, índices base cero; validación de capacidad y overflow antes de leer entradas. Se valida el entorno binary64, nearest-even y subnormales de A/B. No se modifica el entorno FP. Los punteros y capacidades reales son responsabilidad del consumidor.
- Entradas pueden compartir almacenamiento; salidas mutuamente disjuntas y disjuntas de entradas. Workspace real e índices disjuntos de los intervalos activos y entre sí. Se valida intervalo completo declarado de workspace. No se escribe padding de matrices. Las salidas públicas se confirman sólo al final; en error quedan intactas, incluso quality; workspace puede cambiar.
- No malloc, VLA, caché global mutable ni dependencias algebraicas externas en el motor. Se reutiliza exact.c sin cambios. Los factores externos tienen contrato de procedencia a cargo del consumidor: se comprueban formas, finitud, sigma no negativa y orden, pero no se reconstruye A para autenticar cada llamada.
- Tolerancia de rotación 0<rtol<1; presupuesto max_sweeps=0 válido para comprobar convergencia inicial (resolución explícita de la tensión entre presupuesto positivo de NA-F1-C y CTC04/12). Perfil ordinario: 8u, u=2^-53, 100 barridos. Un presupuesto agotado produce ERR_NO_CONVERGENCE sin resultados parciales. Orden estable; signo por componente izquierda de mayor módulo, primer empate. Esto no certifica una base única en multiplicidad.
- quality: sweeps, reconstrucción relativa Frobenius, ortogonalidad izquierda/derecha, residuos espectrales izquierdo/derecho normalizados. Eigen no evalúa derecha; campos no disponibles +0 y bits apagados. SVD evalúa los cinco indicadores. warnings=0 en esta candidatura. Diagnósticos usan magnitudes escaladas y residuos bilineales exactos antes de convertir a mantisa; no prometen redondeo correcto de todos los indicadores.
- Control previo a confirmación: límite candidato L=max(100 max(m,n)u,4 max(m,n) rotation_rtol), para los indicadores publicados. Con 8u, L=100 max(m,n)u. Si no se satisface, ERR_NUMERICAL. No es una garantía de precisión relativa de valores pequeños; se prueban por separado. En escalas extremas no diagonales puede existir fallo explícito. CTC09 y CTC11 exigen éxito en los casos diagonales aprobados, y se contrastan.
- Cálculo de rango estrictamente sobre el producto exacto antes de redondear tau. El umbral informado no se reutiliza como decisión. Si tau redondea infinito, ERR_RANGE. Rango cero válido. Lambda cero se rechaza, el comparador sin regularización usa lstsq. El truncamiento corresponde al modelo A_r, no certifica rango algebraico exacto.

## Workspace (contrato F05 preservado)
D=16(m²+n²+mn+mp+np)+64(m+n+p)+128 doubles; I=8(m+n+p)+32 size_t. Se exige la cota completa incluso si la operación no consume todos los segmentos. p=1 para eigh, svd, pinv y basis; m,n corresponden a A original. Para project p de B y d ambiente. Sin índices escritos en esta implementación de C, pero se exige su reserva por el contrato.

| Operación | Ledger de segmentos reales (doubles) |
|---|---|
| eigh | 2n²+n: matriz candidata, Q, valores propios |
| svd | l·k+k²+k+l+k·n: matriz alta, V temporal, sigma, vector de terminación, Vt; l=max(m,n) |
| pinv | n·m+4r·m: salida y coeficientes escalados |
| lstsq | n·p+4r·p |
| tikhonov | n·p+4k·p |
| project | d·p+4r·p |
| basis | 2d²+d: base completa, candidato temporal y salida |

Los cuatro doubles por coeficiente conservan tres partes de mantisa y exponente entero codificado exactamente; no se reinterpretan buffers double como long double/struct. Los segmentos anteriores están acotados por D para dimensiones válidas. CWS valida en siete operaciones capacidad exacta, real corta, índice corto y alias, con canarios fuera del ledger y atomicidad. No es una certificación exhaustiva de todos los tamaños/punteros posibles.

## Límites de alcance
Schur general/no simétrico queda fuera de esta API, de acuerdo con MP-F1-Final. No hay control automático de lambda, certificación Jordan, sparse algebra, FFI estable, ni sustitución de bibliotecas históricas. El escalamiento interno C es un perfil estable y no conserva todas las expresiones con exactitud bit a bit como A. Los perfiles 53 y 64 bits se contrastaron en Linux; macOS y otras arquitecturas deben reproducirse. La selección de mantisa y el control de calidad previo a confirmación son decisiones explícitas de esta candidatura.
