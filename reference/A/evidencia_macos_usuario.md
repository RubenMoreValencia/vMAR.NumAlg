```
rubenmorevalencia@MacBook-Pro-de-Ruben EC % cd ~/Downloads/EC
rubenmorevalencia@MacBook-Pro-de-Ruben EC % shasum -a 256 -c SHA256SUMS
ACTA_CIERRE_CANDIDATA.md: OK
D03_adenda.csv: OK
EC_control.csv: OK
FormalSpec_auditoria_historica.md: OK
G0.6-C_FORMALSPEC_ALIGNMENT.md: OK
MP-F1_APERTURA_CANDIDATA.md: OK
README.md: OK
contraste_diferencial.c: OK
contraste_diferencial.csv: OK
contraste_resumen.csv: OK
control_cierre_actualizado.csv: OK
evidencia_remota.csv: OK
fuentes_pendientes.csv: OK
oraculo_R.R: OK
prioridades_NumAlg.csv: OK
referencias_y_licencias.md: OK
repositorios.csv: OK
reproducir_macos.sh: OK
resumen.json: OK
run_R_formalspec_bridge_audit.R: OK
vMAR.EQUDIF_native.log: OK
vMAR_native.log: OK
vmar_formalspec_adapter.R: OK
rubenmorevalencia@MacBook-Pro-de-Ruben EC % sh reproducir_macos.sh
Directorio de evidencia: /var/folders/6n/qtgq9mpn6xs322m0_cgqvp240000gn/T//mp-f0-ec.qF4gj0
Clonando en '/var/folders/6n/qtgq9mpn6xs322m0_cgqvp240000gn/T//mp-f0-ec.qF4gj0/vMAR'...
remote: Enumerating objects: 220, done.
remote: Counting objects: 100% (220/220), done.
remote: Compressing objects: 100% (206/206), done.
remote: Total 220 (delta 17), reused 214 (delta 11), pack-reused 0 (from 0)
Recibiendo objetos: 100% (220/220), 282.50 KiB | 927.00 KiB/s, listo.
Resolviendo deltas: 100% (17/17), listo.
HEAD está ahora en cc7e566 Version 2.
cc7e566743c1dbc57de5fec4654ed7ba1572f5c1
Clonando en '/var/folders/6n/qtgq9mpn6xs322m0_cgqvp240000gn/T//mp-f0-ec.qF4gj0/vMAR.EQUDIF'...
remote: Enumerating objects: 78, done.
remote: Counting objects: 100% (78/78), done.
remote: Compressing objects: 100% (71/71), done.
remote: Total 78 (delta 2), reused 78 (delta 2), pack-reused 0 (from 0)
Recibiendo objetos: 100% (78/78), 69.61 KiB | 902.00 KiB/s, listo.
Resolviendo deltas: 100% (2/2), listo.
HEAD está ahora en 14f4d38 Initial commit
14f4d388f3d5dca21675e59e3d2483a6d0493ba8
Clonando en '/var/folders/6n/qtgq9mpn6xs322m0_cgqvp240000gn/T//mp-f0-ec.qF4gj0/vMAR.Prototypes'...
remote: Enumerating objects: 146, done.
remote: Counting objects: 100% (146/146), done.
remote: Compressing objects: 100% (107/107), done.
remote: Total 146 (delta 30), reused 142 (delta 26), pack-reused 0 (from 0)
Recibiendo objetos: 100% (146/146), 114.99 KiB | 582.00 KiB/s, listo.
rubenmorevalencia@MacBook-Pro-de-Ruben EC % EC_RUN="/var/folders/6n/qtgq9mpn6xs322m0_cgqvp240000gn/T/mp-f0-ec.qF4gj0"

for log in \
    vMAR-ctest.log \
    vMAR.EQUDIF-ctest.log \
    prototypes-release.log \
    image-release.log \
    oraculo_R.log
do
    printf '\n===== %s =====\n' "$log"
    if [ -f "$EC_RUN/$log" ]; then
        grep -Ei \
        'PASS|tests passed|failed|error|skipped|not run|omision' \
        "$EC_RUN/$log" || true

        tail -n 8 "$EC_RUN/$log"
    else
        echo "Archivo no disponible"
    fi
done

===== vMAR-ctest.log =====
 1/25 Test  #1: vmar_curvature_experimental_contracts ...   Passed    0.43 sec
 2/25 Test  #2: vmar_core_contracts .....................   Passed    0.32 sec
 3/25 Test  #3: vmar_state_layout_contracts .............   Passed    0.33 sec
 4/25 Test  #4: vmar_formal_contract_alignment ..........   Passed    0.38 sec
 5/25 Test  #5: vmar_formalspec_trace_contracts .........   Passed    0.28 sec
 6/25 Test  #6: vmar_multilayer_contracts ...............   Passed    0.33 sec
 7/25 Test  #7: vmar_multilayer_system_contracts ........   Passed    0.33 sec
 8/25 Test  #8: vmar_multilayer_value_contracts .........   Passed    0.42 sec
 9/25 Test  #9: vmar_multilayer_mechanism_contracts .....   Passed    0.32 sec
10/25 Test #10: vmar_formalspec_trace_export ............   Passed    0.32 sec
11/25 Test #11: vmar_r_parity ...........................   Passed    0.28 sec
12/25 Test #12: vmar_neuron_contracts ...................   Passed    0.29 sec
13/25 Test #13: vmar_activation_contracts ...............   Passed    0.28 sec
14/25 Test #14: vmar_custom_activation_contracts ........   Passed    0.29 sec
15/25 Test #15: vmar_adaptive_control_contracts .........   Passed    0.29 sec
16/25 Test #16: vmar_coupling_invariants ................   Passed    0.28 sec
17/25 Test #17: vmar_regime_contracts ...................   Passed    0.32 sec
18/25 Test #18: vmar_intervention_invariants ............   Passed    0.32 sec
19/25 Test #19: vmar_transfer_invariants ................   Passed    0.29 sec
20/25 Test #20: vmar_adam_reference_contracts ...........   Passed    0.29 sec
21/25 Test #21: vmar_second_moment_contracts ............   Passed    0.33 sec
22/25 Test #22: vmar_memory_contracts ...................   Passed    0.42 sec
23/25 Test #23: vmar_control_contracts ..................   Passed    0.34 sec
24/25 Test #24: vmar_stability_audit_invariants .........   Passed    0.33 sec
25/25 Test #25: vmar_robustness_contracts ...............   Passed    0.31 sec
100% tests passed, 0 tests failed out of 25
      Start 24: vmar_stability_audit_invariants
24/25 Test #24: vmar_stability_audit_invariants .........   Passed    0.33 sec
      Start 25: vmar_robustness_contracts
25/25 Test #25: vmar_robustness_contracts ...............   Passed    0.31 sec

100% tests passed, 0 tests failed out of 25

Total Test time (real) =   8.16 sec

===== vMAR.EQUDIF-ctest.log =====
1/7 Test #1: equdif_f2_contracts ..............   Passed    0.27 sec
2/7 Test #2: equdif_f3_ffi ....................   Passed    0.31 sec
3/7 Test #3: equdif_f4_applied ................   Passed    0.31 sec
4/7 Test #4: equdif_f2_shared .................   Passed    0.69 sec
5/7 Test #5: equdif_f3_ffi_shared .............   Passed    0.30 sec
6/7 Test #6: equdif_f4_applied_shared .........   Passed    0.28 sec
7/7 Test #7: equdif_f2_bank ...................   Passed    0.31 sec
100% tests passed, 0 tests failed out of 7
    Start 6: equdif_f4_applied_shared
6/7 Test #6: equdif_f4_applied_shared .........   Passed    0.28 sec
    Start 7: equdif_f2_bank
7/7 Test #7: equdif_f2_bank ...................   Passed    0.31 sec

100% tests passed, 0 tests failed out of 7

Total Test time (real) =   2.47 sec

===== prototypes-release.log =====
-- Check for working C compiler: /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/clang - skipped
 1/12 Test  #1: pt_o5e_incremental_checkpoint .............   Passed    0.26 sec
 2/12 Test  #2: pt_o5_persistence_contracts ...............   Passed    0.32 sec
 3/12 Test  #3: pt_f1_math_contracts ......................   Passed    0.32 sec
 4/12 Test  #4: pt_f1_fixture_smoke .......................   Passed    0.30 sec
 5/12 Test  #5: pt_f2_calibration_contracts ...............   Passed    0.29 sec
 6/12 Test  #6: pt_f2_fixture_smoke .......................   Passed    0.30 sec
 7/12 Test  #7: pt_f3_incremental_contracts ...............   Passed    0.30 sec
 8/12 Test  #8: pt_f3_fixture_smoke .......................   Passed    0.28 sec
 9/12 Test  #9: pt_f3_f2_revision_calibration_contracts ...   Passed    0.28 sec
10/12 Test #10: pt_f3_f2_fixture_smoke ....................   Passed    0.30 sec
11/12 Test #11: pt_c1_generic_features ....................   Passed    0.28 sec
12/12 Test #12: pt_c1_incremental_telemetry ...............   Passed    0.28 sec
100% tests passed, 0 tests failed out of 12
-- Check for working C compiler: /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/clang - skipped
PT-C1 generic features PASS: class=10 score=0.99326560643992023
PT-P1 Python ctypes PASS: class=10 probability=0.99326560643992023 tie=0
VMAR PROTOTYPES 0.3.5 RELEASE PASS: /var/folders/6n/qtgq9mpn6xs322m0_cgqvp240000gn/T/mp-f0-ec.qF4gj0/vMAR.Prototypes/build-release
-- Generating done
-- Build files have been written to: /var/folders/6n/qtgq9mpn6xs322m0_cgqvp240000gn/T/mp-f0-ec.qF4gj0/vMAR.Prototypes/build-release/consumer
[ 50%] Building C object CMakeFiles/vmar_external_consumer.dir/var/folders/6n/qtgq9mpn6xs322m0_cgqvp240000gn/T/mp-f0-ec.qF4gj0/vMAR.Prototypes/examples/generic_features.c.o
[100%] Linking C executable vmar_external_consumer
[100%] Built target vmar_external_consumer
PT-C1 generic features PASS: class=10 score=0.99326560643992023
PT-P1 Python ctypes PASS: class=10 probability=0.99326560643992023 tie=0
VMAR PROTOTYPES 0.3.5 RELEASE PASS: /var/folders/6n/qtgq9mpn6xs322m0_cgqvp240000gn/T/mp-f0-ec.qF4gj0/vMAR.Prototypes/build-release

===== image-release.log =====
-- Check for working C compiler: /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/clang - skipped
 1/12 Test  #1: pt_o5e_incremental_checkpoint .............   Passed    0.31 sec
 2/12 Test  #2: pt_o5_persistence_contracts ...............   Passed    0.29 sec
 3/12 Test  #3: pt_f1_math_contracts ......................   Passed    0.28 sec
 4/12 Test  #4: pt_f1_fixture_smoke .......................   Passed    0.29 sec
 5/12 Test  #5: pt_f2_calibration_contracts ...............   Passed    0.29 sec
 6/12 Test  #6: pt_f2_fixture_smoke .......................   Passed    0.29 sec
 7/12 Test  #7: pt_f3_incremental_contracts ...............   Passed    0.28 sec
 8/12 Test  #8: pt_f3_fixture_smoke .......................   Passed    0.28 sec
 9/12 Test  #9: pt_f3_f2_revision_calibration_contracts ...   Passed    0.27 sec
10/12 Test #10: pt_f3_f2_fixture_smoke ....................   Passed    0.27 sec
11/12 Test #11: pt_c1_generic_features ....................   Passed    0.28 sec
12/12 Test #12: pt_c1_incremental_telemetry ...............   Passed    0.28 sec
100% tests passed, 0 tests failed out of 12
-- Check for working C compiler: /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/clang - skipped
 1/11 Test  #1: test_trace .......................   Passed    0.28 sec
 2/11 Test  #2: test_metrics .....................   Passed    0.28 sec
 3/11 Test  #3: test_regimes .....................   Passed    0.26 sec
 4/11 Test  #4: test_base ........................   Passed    0.27 sec
 5/11 Test  #5: test_evaluation ..................   Passed    0.29 sec
 6/11 Test  #6: test_ffi .........................   Passed    0.27 sec
 7/11 Test  #7: test_meta_control ................   Passed    0.28 sec
 8/11 Test  #8: test_meta_execution ..............   Passed    0.27 sec
 9/11 Test  #9: test_ffi_shared ..................   Passed    0.58 sec
10/11 Test #10: test_meta_control_shared .........   Passed    0.26 sec
11/11 Test #11: test_meta_execution_shared .......   Passed    0.26 sec
100% tests passed, 0 tests failed out of 11
-- Check for working C compiler: /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/clang - skipped
 1/23 Test  #1: img_o5_public_persistence_contracts ..............   Passed    0.28 sec
 2/23 Test  #2: img_o4_public_exploration_contracts ..............   Passed    0.27 sec
 3/23 Test  #3: img_f1_feature_contracts .........................   Passed    0.27 sec
 4/23 Test  #4: img_f1_prototypes_consumer .......................   Passed    0.28 sec
 5/23 Test  #5: img_f2_dataset_and_normalization .................   Passed    0.28 sec
 6/23 Test  #6: img_f3_decision_and_human_review .................   Passed    0.27 sec
 7/23 Test  #7: img_f4_multires_feature_contracts ................   Passed    0.28 sec
 8/23 Test  #8: img_f4_2_r2_o3_natural_contracts .................   Passed    0.30 sec
 9/23 Test  #9: img_o5_snapshot_archive_fresh_process ............   Passed    5.52 sec
10/23 Test #10: img_o5e_persistent_continuation ..................   Passed    5.67 sec
11/23 Test #11: img_o5f12_confirmed_revision_observation .........   Passed    6.71 sec
12/23 Test #12: img_o5f34_bounded_intervention ...................   Passed    7.84 sec
13/23 Test #13: img_o5f56_policy_library .........................   Passed   11.10 sec
14/23 Test #14: img_o5_catalog_and_interpretation ................   Passed    6.46 sec
15/23 Test #15: img_o4_robust_functional_exploration .............   Passed    3.06 sec
16/23 Test #16: img_f4_2_r2_o3_independent_python_oracle .........   Passed    0.29 sec
17/23 Test #17: img_f4_2_r2_o3_stability_protocol ................   Passed    4.89 sec
18/23 Test #18: img_f2_end_to_end_integration ....................   Passed    0.60 sec
19/23 Test #19: img_f3_calibrated_decision_integration ...........   Passed    0.47 sec
20/23 Test #20: img_f4_multires_png_and_prototypes ...............   Passed    1.79 sec
21/23 Test #21: img_f4_2_manifest_audit_and_real_data_protocol ...   Passed    2.64 sec
22/23 Test #22: img_f4_2_r2_o_development_only ...................   Passed    7.88 sec
23/23 Test #23: img_f4_2_r2_sealed_selection_protocol ............   Passed    2.76 sec
100% tests passed, 0 tests failed out of 23
-- Check for working C compiler: /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/clang - skipped
IMG-F1 Image -> Prototypes PASS: class=10 q=0.92620619708351848 schema=img3232_rgb01_rcolor22_v1
O5 E public visual incremental checkpoint and separation PASS
O5 F56 public immutable policy persistence PASS
O5 C/D public native explanation PASS
O5 public visual persistence consumer PASS: save/load/inspect/transform/decide, mismatched policy/schema refused, no overwrite
-- Check for working C compiler: /Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/clang - skipped
O5E CONTINUITY PASS: {"revisions": 3, "native_recovered": 3, "base_catalog_verified": true, "exact_fresh_decisions": 27, "max_abs_refit": 4.440892098500626e-16, "max_abs_recurrence": 0.0, "final_origins_excluded": 1}
Image + Prototypes + ML consumer PASS
PUBLIC SYNTHETIC CONSUMERS PASS: /private/var/folders/6n/qtgq9mpn6xs322m0_cgqvp240000gn/T/mp-f0-ec.qF4gj0/vMAR.Image/build-release/demo-synthetic
VMAR IMAGE 0.4.12 RELEASE PASS: /var/folders/6n/qtgq9mpn6xs322m0_cgqvp240000gn/T/mp-f0-ec.qF4gj0/vMAR.Image/build-release
    "fresh_cases": "cases/demo_policy_fresh.json",
    "entry_id": "df4042c886962d3fe8636406988db87f2118af974415642deee22762dbfed401"
  }
]
export sha256: 399422784def3e92c10e44334ed222ac3d215fdd0d772e8f938e5397d4a0c7d6

PUBLIC SYNTHETIC CONSUMERS PASS: /private/var/folders/6n/qtgq9mpn6xs322m0_cgqvp240000gn/T/mp-f0-ec.qF4gj0/vMAR.Image/build-release/demo-synthetic
VMAR IMAGE 0.4.12 RELEASE PASS: /var/folders/6n/qtgq9mpn6xs322m0_cgqvp240000gn/T/mp-f0-ec.qF4gj0/vMAR.Image/build-release

===== oraculo_R.log =====
PASS R independiente: 143 estados, 429 componentes por motor; no implica paridad completa del ecosistema.
PASS R independiente: 143 estados, 429 componentes por motor; no implica paridad completa del ecosistema.
rubenmorevalencia@MacBook-Pro-de-Ruben EC % DEST="$HOME/Downloads/EC_Evidencia_Final"

mkdir -p "$DEST"

cp "$EC_RUN/"*.log "$DEST/"
cp "$EC_RUN/"*.csv "$DEST/"

cd "$DEST"

shasum -a 256 *.log *.csv > SHA256SUMS

cd "$HOME/Downloads"

zip -r EC_Evidencia_Final.zip EC_Evidencia_Final
  adding: EC_Evidencia_Final/ (stored 0%)
  adding: EC_Evidencia_Final/vMAR.EQUDIF-build.log (deflated 81%)
  adding: EC_Evidencia_Final/vMAR.EQUDIF-ctest.log (deflated 65%)
  adding: EC_Evidencia_Final/vMAR-build.log (deflated 85%)
  adding: EC_Evidencia_Final/oraculo_R.log (deflated 12%)
  adding: EC_Evidencia_Final/vMAR-config.log (deflated 43%)
  adding: EC_Evidencia_Final/prototypes-release.log (deflated 86%)
  adding: EC_Evidencia_Final/image-release.log (deflated 88%)
  adding: EC_Evidencia_Final/contraste_diferencial.csv (deflated 85%)
  adding: EC_Evidencia_Final/vMAR.EQUDIF-config.log (deflated 42%)
  adding: EC_Evidencia_Final/vMAR-ctest.log (deflated 78%)
  adding: EC_Evidencia_Final/oracle_R_resultados.csv (deflated 60%)
  adding: EC_Evidencia_Final/SHA256SUMS (deflated 40%)
```