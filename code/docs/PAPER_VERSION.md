# Paper version: frozen V1 / 论文版本锁定

Use the annotated **`paper-v1-20261103`** Git tag for the paper artifact. It
points to the same commit as **`v0.3.1`**. Download complete datasets from
[Release v0.3.1](https://github.com/yipeix/iRCX/releases/tag/v0.3.1) using the
[assembly instructions](DOWNLOAD.md). The source-only tag checkout is:

```bash
git clone --branch paper-v1-20261103 --single-branch https://github.com/yipeix/iRCX.git
```

The date in the paper tag identifies the **2026-11-03 model/configuration
adoption**, not the release date or an original development Git commit. The
standalone artifact was packaged later. Keep this paper tag fixed; subsequent
development releases must use different tags.

## What is frozen

- The adopted V1 finite-interlayer model, RECT geometry and original base tables.
  The extraction implementation originates from the frozen `source_finite`
  snapshot. Personal-license declarations, formatting and standalone integration
  were added during packaging; original-to-packaged identities are recorded in
  [fullchip_source_files.json](../provenance/fullchip_source_files.json) and
  [source_files.json](../provenance/source_files.json).
- The three model libraries recorded in the 2026-11-03 adopted configuration,
  plus the legacy initialization captab used by the verified extraction flow.
- The original 13 DEFs, process identities, full expected iRCX SPEF identities,
  StarRC references, OpenRCX baselines and complete comparison observations.

| Captab | SHA-256 | Role |
| --- | --- | --- |
| `patterns.captab` | `2182cab8c7ad7672ea8afde4609ea866955438f1189d4052f9c0571cd1d1f42b` | Adopted V1 base table |
| `finite.captab` | `4a577a7ee14c68b35f656c632784019f77f5f524daa453d41a61c5df6ebaf0d1` | Adopted V1 finite-neighbor table |
| `lef_grid192.captab` | `534cc6ecd7aa94d238196649840d1da60ce09d2356afefc37b5e7fe0290a15c1` | Original nominal-width fallback |
| `fresh_sym5.captab` | `b010dfb2e4e322a41279655e6d10522ebf8b7d48c2974a734c6b143ecd04c56e` | Legacy process initialization |

The later V2 development configuration stores lower/upper crossing components
separately. It is not the configuration behind the paper measurements or this
tag. The development workspace's default launcher is not an input to this
artifact. A newly generated FasterCap/Raphael library is also a separate
characterization and does not replace the frozen tables for paper reproduction.

## How the reproduction command selects V1

`reproduce.sh` builds the included standalone source and runs
`<build-dir>/ircx_extract` by its explicit path. It does not look up a workspace
`ircx` command. Before extraction, `tools/reproduce.py` clears inherited `IRCX_*`
and `OMP_*` variables, loads
[adopted_configuration.json](../provenance/adopted_configuration.json), and
sets all three model-table paths from the bundled dataset manifest. The legacy
captab path is set explicitly in each generated extraction configuration.

Dataset hashes are checked before execution and again at completion. Each new
iRCX SPEF must match its complete adopted output identity in
[expected_outputs.json](../data/paper/expected_outputs.json). A mismatch fails
the command. Comparison ignores only DATE/VENDOR metadata and documented
name-escape normalization; it retains numerical RC records and connections.

The unchanged compiled sources have already passed this complete comparison
for all 13 designs. See [reproduction.json](../provenance/reproduction.json) for
the historical run and [paper_release.json](../provenance/paper_release.json)
for the tag/configuration/library/source/output binding checked for this release.
Threads can change with `--threads`; this is not a rerun of controlled runtime
measurements. Process inputs still need to match the recorded identities.

## 中文说明

论文复现请固定使用 **`paper-v1-20261103`**，它与 **`v0.3.1`** 指向同一提交。
标签中的日期表示论文采用 V1 配置的时间；完整数据下载 v0.3.1 Release 分卷。
后续开发版本应另打标签，保留此论文标签。

论文对应的是 11 月 3 日冻结的 V1 有限邻线模型及原始库。之后工作目录默认入口
切换到的交叉电容分开存储 V2，不是本包的复现入口。这里的脚本显式编译、调用
包内提取器，清除外部 `IRCX_*`/`OMP_*` 环境设置，并按哈希加载原始 captab。
13 个设计已有完整输出一致性验证；任何新运行的输出不匹配都会报错。
FasterCap/Raphael 建库用于新的表征，论文数字复现使用随包冻结的四份 captab。
