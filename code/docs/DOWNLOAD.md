# Download the complete artifact / 下载完整复现包

[Release v1.0.0](https://github.com/yipeix/iRCX/releases/tag/v1.0.0) is publicly
available on GitHub and contains the standalone C++ source, the paper's four
pattern-capacitance tables (`captab`), 15 routed DEFs (10 ISCAS designs + 5
larger open-source designs: Ariane, NVDLA, NutShell, BlackParrot, BOOM), 15
original OpenRCX baseline SPEFs, the 5 large-design STA SDC constraints, the
StarRC `.cmd` template and SPEF comparison scripts
(`data/paper/reference/starrc/` and `tools/compare_spef.py`), and complete
archived capacitance/STA observations. Commercial Golden StarRC SPEFs, licensed
PDK files, and FDM2D implementation source/libraries are not distributed.

Large payloads are split into numbered `.zip.partNNN` files (at most 1900 MiB
each to stay under GitHub's 2 GiB per-asset limit). Download every part and
join them before extraction. GitHub's automatic **Source code (zip/tar.gz)**
downloads contain only the Git checkout and metadata, without the large paper
payloads.

## Download, verify, and extract

Run from a directory with enough free space (allow at least 60 GB for the
downloaded parts, assembled ZIPs, and extracted artifact).

1. Download and extract the base 13-design archive:

```bash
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

2. Download and extract the NutShell + BOOM expansion archive into `ircx-paper-code/`:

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

Alternatively, download the same attachments directly from the public
[Release v1.0.0](https://github.com/yipeix/iRCX/releases/tag/v1.0.0) page, then
run the checksum, assembly, and extraction commands above (using ZIP64-capable
`unzip`). For generating local StarRC Golden SPEFs and running comparisons, see
[data/paper/reference/starrc/README.md](../data/paper/reference/starrc/README.md)
and [USER_INPUTS.md](USER_INPUTS.md).

## 中文说明

[Release v1.0.0](https://github.com/yipeix/iRCX/releases/tag/v1.0.0) 已在 GitHub
公开发布，包含源码、四张模式电容库（`captab`）、全部 15 个布线后 DEF、15 份
OpenRCX 基线 SPEF、5 个大设计的 STA 约束、StarRC `.cmd` 模板与 SPEF 对比脚本以及
完整实验观测数据；商业 Golden StarRC SPEF、受许可限制的工艺文件和 FDM2D 实现源码
不随包分发。

请下载 `v1.0.0` 的全部 `.partNNN` 分卷与 `.sha256` 校验文件，按上面两步先校验每卷、
拼接合并后再解压。用户自备的工艺文件清单见 [USER_INPUTS.md](USER_INPUTS.md)。
