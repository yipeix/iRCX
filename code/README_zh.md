# iRCX：独立寄生提取与论文复现包

这是 Yipei Xu 的个人项目，采用 **BSD-3-Clause**。发布内容包括独立建库、
外部二维场求解器接口、全芯片 RC 提取、论文使用的 **模式电容表（`captab`）、13 份
原始布线 DEF、13 份原始 OpenRCX 完整 SPEF、用于生成 Golden 参考网表的 StarRC `.cmd`
模板与 SPEF 误差对比脚本**，以及完整的逐网、耦合对和端点时序比较数据。入口见
[目录指南](docs/DIRECTORY_GUIDE.md)、[Golden `.cmd` 与对比指南](data/paper/reference/starrc/README.md)
和 [用户输入清单](docs/USER_INPUTS.md)。

v1.0.0 完整复现包采用分卷附件，下载、合并、校验步骤见
[下载指南](docs/DOWNLOAD.md)。Git 仓库提供源码和索引，大体积数据在 Release 中。

论文复现固定使用 **`paper-v1.0.0`**（与 **`v1.0.0`** 同一提交），绑定
论文定稿版提取器及模式电容库；[版本说明](docs/PAPER_VERSION.md)
列出具体哈希、入口与 13 个设计的验证记录。

## 文件在哪里、需要自己准备什么

| 内容 | 位置或准备方式 |
| --- | --- |
| 已提供：论文的模式电容表（`captab`） | `data/paper/captab/`（含 `patterns.captab`、`finite.captab`、`fallback.captab`、`xlayer.captab`） |
| 已提供：13 个设计的 DEF | `data/paper/def/` |
| 已提供：同版本 OpenRCX 完整 SPEF | `data/paper/baselines/openrcx/<design>.spef`；[索引与对应关系](data/paper/baselines/openrcx/README.md) |
| 已提供：Golden StarRC `.cmd` 模板与对比脚本 | `data/paper/reference/starrc/cmd.template`、`run_starrc_golden.sh`、`tools/compare_spef.py` |
| 已提供：完整比较观测和论文表格 | `data/paper/reference/`、`evidence/`、`evidence/paper_tables/` |
| 仅复算已发布统计 | 安装 Python 3.11+ 即可，不需要额外工艺文件 |
| 用提供的 `captab` 直接提取 iRCX SPEF | 自备原始工艺 LEF、ITF、层映射，以及支持 Python/OpenDB 的 OpenROAD 和编译环境 |
| 生成 Golden SPEF 并对比 iRCX 与 OpenRCX 差距 | 用 `run_starrc_golden.sh` 生成 `cmd.<case>` 并运行 StarRC，再用 `tools/compare_spef.py` 对比 |
| 用外部求解器重新生成 captab | 自备实际工艺 ITF、标称线宽 map、求解器 JSON 配置，并安装 FasterCap 或 Raphael；合成示例输入已提供 |

全部设计共需 **83 份 LEF、1 份 ITF、1 份层映射**（按内容哈希去重）。
ITF 为 `cln28hpc+_1p09m+ut-alrdl_6x2z_typical.itf`，层映射为
`tsmcn28_9lm6X2ZUTRDL.star2def.map`；每个文件的名字、哈希和设计对应关系见
[准确清单](data/paper/required_process_files.json)。可将有使用权限的文件保存在
任意本地目录，通过 `--process-root` 指定。提取工作流不需要时序 `.db`、SDC
或门级网表。独立重跑 OpenRCX 还需工艺 RC rules；独立重跑商业参考/STA 还需
相应工具、许可、时序库、网表和约束，这些额外重跑不由本包的一键命令执行。

## 一条命令复现论文提取结果

环境要求：Linux、Python 3.11+、CMake 3.20+、C++20 编译器（已用 GCC 13
验证）、OpenMP、Boost 1.74+ 头文件，以及支持 Python/OpenDB 的 OpenROAD。
普通构建不需要 Flex/Bison 或 Python 第三方包。OpenROAD 安装参考
[官方说明](https://openroad.readthedocs.io/en/latest/user/Build.html)。

将自己有使用权限的原始工艺 LEF、ITF 和层映射文件放在本地目录。脚本按
[data/paper/required_process_files.json](data/paper/required_process_files.json)
的文件名和 SHA-256 查找、核对；可重复指定多个 `--process-root`。

```bash
bash reproduce.sh \
  --process-root /path/to/your/licensed/process \
  --openroad /path/to/openroad \
  --output ../paper-reproduction --jobs 4 --threads 64
```

该命令自动完成数据校验、编译与测试、DEF 导入、全芯片提取、完整 SPEF 对照、
逐项数据统计和论文表格校验。任何阶段失败都会返回非零状态并保留日志。
`run.json` 只有在全部检查通过后才记为 `verified`。输出目录必须是新目录。
先试小设计时加 `--cases s713`；不指定则运行全部 13 个设计。

同一提取实现在包含空格的迁移目录中，以 64 个提取线程完成全部 13 个设计的
复现，完整 SPEF 均与原论文输出匹配；57 项检查及 9 项 sanitizer 检查通过。
该次源码哈希、运行结果和日志见 [验证记录](provenance/reproduction.json)。
此前补充 OpenRCX 文件只改变打包程序和发布测试；新增校验及 s713 实跑记录见
[补充发布验证](provenance/openrcx_release.json)。
本次 v0.3.1 仅补充原始 StarRC 数据、说明和发布元数据，程序源码未改变。
全部文件哈希核对和历史验证适用范围见 [StarRC 发布记录](provenance/starrc_release.json)。

这里直接复用随包提供的 `captab`，**不需要 FDM2D、FasterCap、Raphael 或商业提取器即可生成 iRCX SPEF**。
受许可约束的 T28 工艺文件（PDK）与商业工具生成的 Golden StarRC `.spef` 网表不随仓库分发。
用户可使用随包提供的 `data/paper/reference/starrc/cmd.template` 和 `run_starrc_golden.sh` 生成 Golden StarRC `.spef`，并通过 `tools/compare_spef.py` 直接对比 iRCX SPEF 与 OpenRCX SPEF 相对于 Golden StarRC SPEF 的逐网总电容、对地电容和耦合电容误差差距（详见 [Golden `.cmd` 与对比指南](data/paper/reference/starrc/README.md)）。
BlackParrot 历史验证峰值 RSS 为 256.4 GiB；全套运行建议准备至少 384 GiB
内存的服务器，并留出 100 GB 工作磁盘空间。

## 两步生成新的 captab

```bash
bash build.sh --jobs 4
bash run.sh \
  --itf library_generation/examples/synthetic.itf \
  --width-map library_generation/examples/nominal_widths.map \
  --solver-config library_generation/examples/fastercap.json \
  --samples-per-family 1 --validation-count 1 --threads 2 \
  --output ../synthetic-run
```

先独立安装 FasterCap 并加入 PATH，或在求解器配置副本中填写 `executable`。
成功后 `../synthetic-run/library/` 下生成 `patterns.captab` 和 `finite.captab`；
每个案例的输入、日志及验收结果也会保留。真实工艺需要平面 ITF、各层标称线宽
和求解器配置。`--samples-per-family 128` 使用论文采样密度；`--with-fallback`
增加标称线宽 fallback 表。完整说明见 [建库指南](library_generation/README.md)。

| 求解器 | 接口与验证状态 |
| --- | --- |
| FasterCap | 原生二维接口；已实跑合成工艺，附 64 条基础模式、32 条有限邻线模式和 126 次求解记录。 |
| Raphael | RC2 输入、调用、解析和网格细化接口；按作者要求暂不做实机验证。 |
| 私有求解器 | 独立进程 JSON 协议；实现放在发布目录外。 |

选择 FasterCap 是因为其支持原生二维截面；MIT FastCap 主要用于三维求解。
换求解器后需要重新表征和数值验证，不能承诺得到原始 captab 的相同数值或耗时。
原始 FDM2D 仅保留声明和几何类型；包内没有其实现、目标文件、可执行文件、静态库
或动态库。第三方求解器独立安装，遵循其自身许可。

## 检查与上传文件准备

```bash
bash run_checks.sh
bash build.sh --build-dir ../ircx-asan --sanitize --jobs 4
python3 -B tools/paper_data.py
# 无需 PDK 或 EDA 工具，重新计算论文完整比较数据的统计值：
python3 -B tools/analyze_paper.py --output ../paper-statistics.json
```

构建和运行结果始终放在项目目录外；默认构建位置为 `../ircx-build`。
修改后准备新的上传包：

```bash
python3 -B tools/release.py manifest
bash run_checks.sh
python3 -B tools/release.py zip --output ../ircx-paper-code.zip
```

目标 zip 必须不存在。打包脚本逐文件检查文本内容和哈希，拒绝编译产物、嵌套
压缩包、符号链接和缓存；只生成本地文件，不自动上传。
[论文对应说明](docs/PAPER_ALIGNMENT.md) 区分实际重跑、原始数据分析和仍需外部
工具的实验。许可证见 [LICENSE](LICENSE)，真实第三方许可保留在 [NOTICE](NOTICE)。
