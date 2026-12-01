# iRCX

Yipei Xu 的个人寄生提取与论文复现项目，采用 **BSD-3-Clause**。
仓库保持 **Private**，仓库及 Release 附件均需有权限的 GitHub 账号访问。
论文题目：*iRCX: High-Accuracy Open-Source Parasitic Extraction with a Million-Scale 2-D Pattern Library*（《iRCX：基于百万级二维模式库的高精度开源寄生参数提取》）。

[English](README.md) · [完整复现包 v1.0.0](https://github.com/yipeix/iRCX/releases/tag/v1.0.0) ·
[详细中文指南](code/README_zh.md) · [Golden `.cmd` 与对比指南](code/data/paper/reference/starrc/README.md) ·
[用户自备文件清单](code/docs/USER_INPUTS.md)

论文复现固定使用 **`paper-v1.0.0`**（与 **`v1.0.0`** 同一提交），绑定
论文定稿版提取器及模式电容库；[版本说明](code/docs/PAPER_VERSION.md)
列出具体哈希、入口与 13 个设计的验证记录。

## 下载完整包

v1.0.0 完整复现包包含独立提取与建库 C++ 源码、论文使用的模式电容表（`captab`）、
15 份布线 DEF（10 个 ISCAS 设计 + 5 个开源大设计：`Ariane`、`NVDLA`、`NutShell`、`BlackParrot`、`BOOM`）、
15 份 OpenRCX 基线完整 SPEF、5 个大设计的 PrimeTime STA 约束（`data/paper/reference/sdc/`）、
用于生成 Golden 参考网表的 StarRC `.cmd` 模板与 SPEF 对比脚本（`data/paper/reference/starrc/`
与 `tools/compare_spef.py`），以及完整的电容与时序观测数据。受许可限制，T28 工艺文件（PDK）、
`fdm2d` 求解器实现源码/静态库以及商业工具生成的 Golden StarRC `.spef` 网表均不随仓库分发。

1. 下载基础 13 设计复现包（含 4 份 `captab` 与全部源码）：

```bash
gh auth login
gh release download v1.0.0 --repo yipeix/iRCX \
  --pattern 'ircx-paper-code.zip.part*' \
  --pattern ircx-paper-code.parts.sha256 \
  --pattern ircx-paper-code.zip.sha256 \
  --pattern ircx-paper-code.verification.json \
  --dir ircx-v1.0.0-download
cd ircx-v1.0.0-download
sha256sum -c ircx-paper-code.parts.sha256 && \
  cat ircx-paper-code.zip.part[0-9][0-9][0-9] > ircx-paper-code.zip && \
  sha256sum -c ircx-paper-code.zip.sha256 && \
  unzip ircx-paper-code.zip
```

2. 下载 `NutShell` + `BOOM` 两个新增开源大设计扩展包并解压覆盖至同一目录：

```bash
gh release download v1.0.0 --repo yipeix/iRCX \
  --pattern 'ircx-large-add2-nutshell-boom.zip.part*' \
  --pattern ircx-large-add2-nutshell-boom.parts.sha256 \
  --pattern ircx-large-add2-nutshell-boom.zip.sha256 \
  --dir ircx-v1.0.0-download
cd ircx-v1.0.0-download
sha256sum -c ircx-large-add2-nutshell-boom.parts.sha256 && \
  cat ircx-large-add2-nutshell-boom.zip.part[0-9][0-9][0-9] > ircx-large-add2-nutshell-boom.zip && \
  sha256sum -c ircx-large-add2-nutshell-boom.zip.sha256 && \
  unzip -o ircx-large-add2-nutshell-boom.zip
cd ircx-paper-code
python3 -B tools/paper_data.py
```

## 直接使用随包 `captab` 生成 SPEF 并与 Golden 对比

提供本地 T28 工艺文件、编译环境及 OpenROAD 后，可一键提取 iRCX SPEF 并与 OpenRCX 及 Golden StarRC 对比：

```bash
# 1. 直接利用随包提供的 captab + DEF 提取 iRCX SPEF
bash reproduce.sh \
  --process-root /path/to/your/licensed/T28 \
  --openroad /path/to/openroad \
  --output ../paper-reproduction --threads 64 --jobs 4

# 2. 根据 cmd.template 生成各设计的 StarRC cmd.<case>（若本地安装了 StarXtract 则自动提取 Golden SPEF）
bash data/paper/reference/starrc/run_starrc_golden.sh \
  --process-root /path/to/your/licensed/T28 \
  --nxtgrd /path/to/cln28hpc+_1p09m+ut-alrdl_6x2z_typical.nxtgrd \
  --output ../golden-starrc --cases s713

# 3. 对比 iRCX SPEF 与 OpenRCX SPEF 相对于 Golden StarRC SPEF 的误差差距
python3 -B tools/compare_spef.py \
  --case s713 \
  --golden ../golden-starrc/s713/s713.spef \
  --ircx ../paper-reproduction/cases/s713/spef/s713_typical_25C.spef \
  --openrcx data/paper/baselines/openrcx/s713.spef
```

## 数据位置与自备内容

| 内容 | 完整包内位置 |
| --- | --- |
| 论文模式电容表（`captab`） | `data/paper/captab/`（含 `patterns.captab`、`finite.captab`、`fallback.captab`、`xlayer.captab`） |
| 15 份布线 DEF | `data/paper/def/` |
| 15 份 OpenRCX 基线 SPEF | `data/paper/baselines/openrcx/` |
| 5 个开源大设计 STA 约束与汇总 | `data/paper/reference/sdc/`、`large5_capacitance.json`、`large5_sta.json` |
| Golden StarRC `.cmd` 模板与对比工具 | `data/paper/reference/starrc/cmd.template`、`run_starrc_golden.sh`、`tools/compare_spef.py` |
| 完整原始比较观测 | `data/paper/reference/` |

许可证与引用见 [LICENSE](LICENSE)、[NOTICE](NOTICE)、[CITATION.cff](CITATION.cff)。
