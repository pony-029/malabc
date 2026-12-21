# Contract Wiki (derived read-only view)

> 由 `contracts/index/contracts.sqlite` 只读导出；**不是执行真源**，不可反写索引；运行时/生成器只消费二进制/生成配置。

## Target Workspaces

- `pilot_hcat2:1.0.0` algorithm=`pilot_hcat2` target=`mcu_256k:1.0.0`
- `pilot_plus1:1.0.0` algorithm=`pilot_plus1` target=`mcu_256k:1.0.0`
- `pilot_sum_by_row:1.0.0` algorithm=`sum_by_row` target=`cortex_a_tcm_ddr:1.0.0`

### Allocations
- `pilot_hcat2:1.0.0/a` section=`tcm` dtype=`f64` shape=`[2, 2]` align=8
- `pilot_hcat2:1.0.0/b` section=`tcm` dtype=`f64` shape=`[2, 3]` align=8
- `pilot_hcat2:1.0.0/tmp` section=`tcm` dtype=`f64` shape=`[2, 5]` align=8
- `pilot_hcat2:1.0.0/y` section=`tcm` dtype=`f64` shape=`[2, 5]` align=8
- `pilot_plus1:1.0.0/a` section=`tcm` dtype=`f64` shape=`[1, 3]` align=8
- `pilot_plus1:1.0.0/tmp` section=`tcm` dtype=`f64` shape=`[1, 3]` align=8
- `pilot_plus1:1.0.0/x` section=`tcm` dtype=`f64` shape=`[1, 3]` align=8
- `pilot_plus1:1.0.0/y` section=`tcm` dtype=`f64` shape=`[1, 3]` align=8
- `pilot_sum_by_row:1.0.0/a` section=`dtcm` dtype=`f64` shape=`[2, 3]` align=8
- `pilot_sum_by_row:1.0.0/tmp` section=`dtcm` dtype=`f64` shape=`[2, 3]` align=8
- `pilot_sum_by_row:1.0.0/y` section=`dtcm` dtype=`f64` shape=`[2, 1]` align=8

## Triplet Mappings (stable IDs; path not identity)

| mapping | ms_id | mir_id | target_id | backend | profile | function |
|---|---|---|---|---|---|---|
| `map:07b4ad047e3685dfa04fbd69` | `ms:299f1f55093466a719fb931ce58ecad0` | `mir:f82aaef31e1d9a6c0bd069fa5d56c8e2` | `ts:8ea0b580503b95cfb23e4a749c087ded` | c | cortex_a_tcm_ddr:1.0.0 | sum_by_row |
| `map:338c8628769e709f36edb4cc` | `ms:299f1f55093466a719fb931ce58ecad0` | `mir:f82aaef31e1d9a6c0bd069fa5d56c8e2` | `ts:0570b0b886700af7ec2ce674727098ba` | rust | cortex_a_tcm_ddr:1.0.0 | sum_by_row |
| `map:68dc58d7a687420f9b858b75` | `ms:a37e3b01578c77b21234130b88f9ce6e` | `mir:b6d87dffbb3dbd4af2d698a1359df839` | `ts:7f30c1b39fbf3fd4d2cc15b3043967dc` | c | mcu_256k:1.0.0 | hcat2 |
| `map:a7fa1fdce6ecd3dbdea31fdb` | `ms:f85000252d2f54491ccad57df02100f3` | `mir:c9172adc1b42aa97b29b35bc49ad68c8` | `ts:2733d44b3c2889c8220d44bb3ea9d260` | rust | mcu_256k:1.0.0 | plus1 |
| `map:bdec02316f7ccd8a1029e14c` | `ms:f85000252d2f54491ccad57df02100f3` | `mir:c9172adc1b42aa97b29b35bc49ad68c8` | `ts:0e7bd1e1e5871dd7c02cd2e5330094ab` | c | mcu_256k:1.0.0 | plus1 |
| `map:c2ecd1753ac49787524a0af4` | `ms:a37e3b01578c77b21234130b88f9ce6e` | `mir:b6d87dffbb3dbd4af2d698a1359df839` | `ts:4f274c5fa2a97eb9dc521be0e1db47b2` | rust | mcu_256k:1.0.0 | hcat2 |

## Evidence Anchors
- `ev:019b2c567d2c35567bbe0b8a` (source_anchor)

## Generation Snapshots
- `FS-R1594-MAPPING-PILOT-20261220` commit=`b718aff9` corpus_fp=`8a1289387318441d` manifest=`53903503511f5cc3b0c07df82d8d4d18187b0a1950807add66631f72dc073a3e`
