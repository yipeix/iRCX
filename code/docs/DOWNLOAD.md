# Download the complete artifact / 下载完整复现包

[Release v0.3.1](https://github.com/yipeix/iRCX/releases/tag/v0.3.1) contains the
source, four original captabs, 13 DEFs, 13 OpenRCX SPEFs, 13 StarRC reference
SPEFs and the complete archived comparison observations. The repository is
currently **Private**; use an authorized GitHub account.

The full ZIP is distributed as numbered `ircx-paper-code.zip.partNNN` files,
starting at `000`. Each part is at most 1900 MiB because
[GitHub requires each Release asset to be under 2 GiB](https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases#storage-and-bandwidth-quotas).
These are byte slices of one ZIP. Download every part and join them before
extraction. GitHub's automatic **Source code (zip/tar.gz)** downloads contain
only the source checkout and metadata, without the large paper payloads.

## Download, check and extract

Run from a directory with enough free space. Use a new `ircx-v0.3.1-download`
directory so files from older releases cannot be mixed in. Allow at least
60 GB for the downloaded parts, assembled ZIP and extracted artifact; the
full extraction workflow needs additional working space as documented in
the [paper guide](../data/paper/README.md).

```bash
gh auth login
gh release download v0.3.1 --repo yipeix/iRCX \
  --pattern 'ircx-paper-code.zip.part*' \
  --pattern ircx-paper-code.parts.sha256 \
  --pattern ircx-paper-code.zip.sha256 \
  --pattern ircx-paper-code.verification.json \
  --dir ircx-v0.3.1-download
cd ircx-v0.3.1-download
sha256sum -c ircx-paper-code.parts.sha256 && \
  cat ircx-paper-code.zip.part[0-9][0-9][0-9] > ircx-paper-code.zip && \
  sha256sum -c ircx-paper-code.zip.sha256 && \
  unzip ircx-paper-code.zip
cd ircx-paper-code
python3 -B tools/paper_data.py
```

Alternatively, download the same attachments through the Release page while
signed in, then run the checksum, assembly and extraction commands above.
Use ZIP64-capable `unzip` (Info-ZIP 6.0 was used for release verification).
The audit JSON records the full archive and dataset identities. The two
checksum files verify every downloaded part and the reconstructed ZIP.

The complete original StarRC files are at
`data/paper/reference/spef/<design>.spef`; OpenRCX files are at
`data/paper/baselines/openrcx/<design>.spef`. Their capacitance units differ:
**fF for StarRC, pF for OpenRCX**. See the
[StarRC comparison guide](../data/paper/reference/spef/README.md).

## 中文说明

请下载 v0.3.1 的**全部 `.partNNN` 分卷、两个 `.sha256` 文件和审计 JSON**。
这些分卷需按编号拼接，不能单独解压。上面的命令先校验每卷，再合并、校验完整
ZIP，最后解压。自动生成的 “Source code” 附件只含 Git 仓库内容。

完整包已包含论文对应的 13 份 StarRC 原始 SPEF，无需安装 StarRC 即可读取。
复现者仍需自行提供重新提取所需的工艺 LEF、ITF、层映射和 OpenROAD；
准确清单见 [USER_INPUTS.md](USER_INPUTS.md)。解压后，一键提取入口仍为
`bash reproduce.sh ...`。本次补充的是已有论文参考输出，没有重新运行 StarRC。
