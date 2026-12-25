# system-lab

面向 AI Infra 学习的 C++、Python 与后续 CPU/CUDA 实验仓库。按 **任务日期＋主题** 归档，每个日期目录集中保存源码、脚本、小型样例、构建配置和复现说明。

## 学习索引

| 任务日期 | 主题与说明 | 构建目标 |
| --- | --- | --- |
| 2026-09-23 | [向量统计与 Python 对照](labs/2026/09/2026-09-23_statistics/README.md) | `day_260923` |
| 2026-09-24 | [RAII、文件输出与二分查找](labs/2026/09/2026-09-24_raii_search/README.md) | `day_260924_1`、`day_260924_2`、`day_260924_3` |
| 2026-09-25 | [向量统计练习快照](labs/2026/09/2026-09-25_statistics/README.md) | `day_260925` |
| 2026-09-28 | [拷贝、移动、所有权与 Python CSV](labs/2026/09/2026-09-28_move_semantics/README.md) | `day_260928_1`、`day_260928_2`、`day_260928_3`、`day_260928_4` |
| 2026-09-29 | [排序、筛选、模板与 Two Sum](labs/2026/09/2026-09-29_stl_algorithms/README.md) | `day_260929` |
| 2026-09-30 | [Python 生成 CSV 与 C++ 读取统计](labs/2026/09/2026-09-30_csv_stats/README.md) | `day_260930` |
| 未标日期 | [向量求和入门示例](labs/undated_sum/README.md) | `MyApp` |

目录日期沿用原任务日期，实际补做、修复时间由 Git 提交记录。迁移保留全部 12 个旧构建目标。代码归档、构建通过与学习任务完成分别记录；既有功能验证状态见各日期说明。

## 目录与构建职责

```text
system-lab/
├── CMakeLists.txt                # 项目、语言标准、输出位置与日期入口
├── README.md                     # 日期索引与统一构建说明
├── labs/
│   ├── 2026/09/
│   │   ├── 2026-09-23_statistics/
│   │   ├── 2026-09-24_raii_search/
│   │   ├── 2026-09-25_statistics/
│   │   ├── 2026-09-28_move_semantics/
│   │   ├── 2026-09-29_stl_algorithms/
│   │   └── 2026-09-30_csv_stats/
│   └── undated_sum/
├── docs/
│   ├── repository_guide.md       # 新增日期实验与 Git 使用方式
│   ├── layout_migration.md       # 旧路径对照与本次验证记录
│   └── environment/
│       └── original_env_info.txt # 原仓库环境快照
└── build/                       # 本机构建目录，不提交
```

每个日期目录的 `CMakeLists.txt` 定义自己的可执行目标；年份、月份目录只负责分类。未来线程队列、CPU GEMM、CUDA 实验仍按日期加入，尚未开始的任务不提前建立空目录。

## 环境要求

- CMake 3.23 或以上、支持 C++17 的编译器。
- Python 3；已有 Python 练习只使用标准库。
- 下列命令均从仓库根目录执行。
- `docs/environment/original_env_info.txt` 是原仓库保留的环境信息，不代表当前运行机器；做性能实验时另行记录实际设备与软件版本。

## Ubuntu / Bash

```bash
cmake -S . -B build/debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug --parallel
```

只构建某一天的目标：

```bash
cmake --build build/debug --target day_260930
./build/debug/bin/day_260930 labs/2026/09/2026-09-30_csv_stats/fixtures/data.csv
```

## Windows / PowerShell

已安装 Visual Studio 2022 的 C++ 构建工具时：

```powershell
cmake -S . -B build/debug -G "Visual Studio 17 2022" -A x64
cmake --build build/debug --config Debug --parallel
./build/debug/bin/Debug/day_260930.exe labs/2026/09/2026-09-30_csv_stats/fixtures/data.csv
$LASTEXITCODE
```

Visual Studio 使用多配置构建，`Debug` 或 `Release` 在构建时选择；Ubuntu 常用的单配置生成器通过配置时的 `CMAKE_BUILD_TYPE` 选择。切换生成器或机器时使用新的构建目录。

## 数据与结果

- `fixtures/` 保存小型固定输入和历史样例，提交到 Git。
- `generated/` 保存可重新生成的输出，由 `.gitignore` 忽略。
- CSV 生成器会覆盖指定文件；日常建议输出到 `generated/`，仅在明确更新样例时写入 `fixtures/`。
- 后续性能报告应保留选定的原始结果、输入规模、正确性检查、设备、编译选项和计时边界；不要一概忽略所有 CSV。

## 回溯与扩展

查看 [仓库组织与 Git 指南](docs/repository_guide.md)，以及 [本次目录迁移对照](docs/layout_migration.md)。整个仓库只保留根目录的一份 `.git`，日期目录不单独初始化仓库。
