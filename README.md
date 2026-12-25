# system-lab

从 C++ 单线程 CSV 统计开始，逐步练习并发、网络、性能分析与推理系统。连续几周的工作在同一个项目里迭代，原有练习按日期归档。

## 今天从哪里开始

**第 1 至 5 周** 打开 [projects/stream_stats](projects/stream_stats/README.md)。第 1 天在仓库根目录执行 `cd projects/stream_stats`，先用两份样例运行 [原版单文件程序](projects/stream_stats/src/main.cpp)，再按手册拆分文件。以后的日课继续用这个目录。

| 周次 | 存放位置 | 学习内容 |
| --- | --- | --- |
| 1–5 | [projects/stream_stats/](projects/stream_stats/) | 逐行统计、测试、有界队列、并发与性能测量 |
| 6 | `experiments/cpu_cache/` | 矩阵遍历与 CPU 缓存 |
| 7–8 | `projects/network_service/` | TCP 客户端与统计服务 |
| 9 | `experiments/cuda_basics/` | CUDA 入门 |
| 10–11 | `experiments/cuda_kernels/` | 矩阵转置与归约 |
| 12–13 | `experiments/pytorch_basics/` | 注意力与 KV 缓存 |
| 14–17 | `projects/inference_system/` | 推理测量、优化与复现 |

第 6 周起的目录在对应任务开始时创建。独立实验看 [experiments](experiments/README.md)，算法练习看 [algorithms](algorithms/README.md)。[学习日志](docs/learning_log/README.md) 记当天遇到的问题和验证结果，[阶段报告](docs/reports/README.md) 汇总可以复现的结论。提交和跨机器同步见 [仓库指南](docs/repository_guide.md)。

## 历史练习索引

| 任务日期 | 主题与说明 | 构建目标 |
| --- | --- | --- |
| 2026-09-23 | [向量统计与 Python 对照](labs/2026/09/2026-09-23_statistics/README.md) | `day_260923` |
| 2026-09-24 | [RAII、文件输出与二分查找](labs/2026/09/2026-09-24_raii_search/README.md) | `day_260924_1`、`day_260924_2`、`day_260924_3` |
| 2026-09-25 | [向量统计练习快照](labs/2026/09/2026-09-25_statistics/README.md) | `day_260925` |
| 2026-09-28 | [拷贝、移动、所有权与 Python CSV](labs/2026/09/2026-09-28_move_semantics/README.md) | `day_260928_1`、`day_260928_2`、`day_260928_3`、`day_260928_4` |
| 2026-09-29 | [排序、筛选、模板与 Two Sum](labs/2026/09/2026-09-29_stl_algorithms/README.md) | `day_260929` |
| 2026-09-30 | [Python 生成 CSV 与 C++ 读取统计](labs/2026/09/2026-09-30_csv_stats/README.md) | `day_260930` |
| 未标日期 | [向量求和入门示例](labs/undated_sum/README.md) | `MyApp` |

保留 12 个旧构建目标和各次练习的说明、样例及调试记录。原有路径见 [迁移对照](docs/layout_migration.md)。

## 从仓库根目录构建全部程序

以下命令用于一起编译历史练习和当前项目。只做日课时，使用 [项目自己的构建命令](projects/stream_stats/README.md)，两种方式的输出目录不同。

- CMake 3.23 或以上、支持 C++17 的编译器。
- Python 3；已有 Python 练习只使用标准库。
- 下列命令均从仓库根目录执行。
- `docs/environment/original_env_info.txt` 是原仓库保留的环境信息，不代表当前运行机器；做性能实验时另行记录实际设备与软件版本。

### Ubuntu / Bash

```bash
cmake -S . -B build/debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug --parallel
```

只复现 9 月 30 日的程序时可以指定目标。

```bash
cmake --build build/debug --target day_260930
./build/debug/bin/day_260930 labs/2026/09/2026-09-30_csv_stats/fixtures/data.csv
```

### Windows / PowerShell

以下命令使用 Visual Studio 2022 的 C++ 构建工具。

```powershell
cmake -S . -B build/debug -G "Visual Studio 17 2022" -A x64
cmake --build build/debug --config Debug
./build/debug/bin/Debug/day_260930.exe labs/2026/09/2026-09-30_csv_stats/fixtures/data.csv
$LASTEXITCODE
```

Visual Studio 在构建时选择 `Debug` 或 `Release`。Ubuntu 常用的单配置生成器通过配置时的 `CMAKE_BUILD_TYPE` 选择。切换生成器或机器时使用新的构建目录。

## 数据与结果

- `fixtures/` 保存小型固定输入和历史样例，提交到 Git。
- `generated/` 保存可重新生成的输出，由 `.gitignore` 忽略。
- CSV 生成器会覆盖指定文件。日常输出到 `generated/`，避免改写固定样例。
- 项目实测数据写进 [测量记录](projects/stream_stats/docs/benchmark.md)，保留输入规模、正确性检查、设备、编译选项和计时边界。
