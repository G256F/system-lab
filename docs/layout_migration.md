# 2026-10-11 日期目录迁移

原仓库：`https://github.com/G256F/system-lab.git`。起点提交：`4da7086b80891da0260dbcdde71906383039b0c3`。保留完整 Git 历史与原远程地址，本地分支为 `chore/date-layout`。

## 路径对照

| 原路径 | 当前路径 |
| --- | --- |
| `src/day_260923.cpp` | `labs/2026/09/2026-09-23_statistics/day_260923.cpp` |
| `Python-src/day_260923.py` | `labs/2026/09/2026-09-23_statistics/day_260923.py` |
| `src/day_260924_1.cpp` | `labs/2026/09/2026-09-24_raii_search/day_260924_1.cpp` |
| `src/day_260924_2.cpp` | `labs/2026/09/2026-09-24_raii_search/day_260924_2.cpp` |
| `src/day_260924_3.cpp` | `labs/2026/09/2026-09-24_raii_search/day_260924_3.cpp` |
| `test_file/260924/sample_0.txt` | `labs/2026/09/2026-09-24_raii_search/fixtures/sample_0.txt` |
| `test_file/260924/sample_1.txt` | `labs/2026/09/2026-09-24_raii_search/fixtures/sample_1.txt` |
| `test_file/260924/sample_2.txt` | `labs/2026/09/2026-09-24_raii_search/fixtures/sample_2.txt` |
| `test_file/260924/sample_3.txt` | `labs/2026/09/2026-09-24_raii_search/fixtures/sample_3.txt` |
| `test_file/260924/sample_4.txt` | `labs/2026/09/2026-09-24_raii_search/fixtures/sample_4.txt` |
| `src/day_260925.cpp` | `labs/2026/09/2026-09-25_statistics/day_260925.cpp` |
| `src/day_260928_1.cpp` | `labs/2026/09/2026-09-28_move_semantics/day_260928_1.cpp` |
| `src/day_260928_2.cpp` | `labs/2026/09/2026-09-28_move_semantics/day_260928_2.cpp` |
| `src/day_260928_3.cpp` | `labs/2026/09/2026-09-28_move_semantics/day_260928_3.cpp` |
| `src/day_260928_4.cpp` | `labs/2026/09/2026-09-28_move_semantics/day_260928_4.cpp` |
| `Python-src/day_260928.py` | `labs/2026/09/2026-09-28_move_semantics/day_260928.py` |
| `test_file/260928/data.csv` | `labs/2026/09/2026-09-28_move_semantics/fixtures/data.csv` |
| `src/day_260929.cpp` | `labs/2026/09/2026-09-29_stl_algorithms/day_260929.cpp` |
| `src/day_260930.cpp` | `labs/2026/09/2026-09-30_csv_stats/main.cpp` |
| `Python-src/day_260930.py` | `labs/2026/09/2026-09-30_csv_stats/generate_data.py` |
| `test_file/260930/data.csv` | `labs/2026/09/2026-09-30_csv_stats/fixtures/data.csv` |
| `test_file/260930/data1.csv` | `labs/2026/09/2026-09-30_csv_stats/fixtures/data1.csv` |
| `test_file/260930/data2.csv` | `labs/2026/09/2026-09-30_csv_stats/fixtures/data2.csv` |
| `test_file/260930/large.csv` | `labs/2026/09/2026-09-30_csv_stats/fixtures/large.csv` |
| `test_file/260930/medium.csv` | `labs/2026/09/2026-09-30_csv_stats/fixtures/medium.csv` |
| `test_file/260930/null.csv` | `labs/2026/09/2026-09-30_csv_stats/fixtures/null.csv` |
| `test_file/260930/small.csv` | `labs/2026/09/2026-09-30_csv_stats/fixtures/small.csv` |
| `src/main.cpp` | `labs/undated_sum/main.cpp` |
| `env_info.txt` | `docs/environment/original_env_info.txt` |
| `README.md` | `labs/2026/09/2026-09-30_csv_stats/README.md` |

## 构建与读写位置调整

- 顶层项目名改为 `system_lab`，保留全部 12 个原构建目标。
- 每个日期目录维护自己的目标，输出集中在构建目录的 `bin/` 下。
- Windows 的微软编译器启用 UTF-8；原仓库中不存在的公共 `include/` 配置移除。
- 9 月 24 日文件输出示例改为可传入的输出目录，默认写入根目录下 `generated/2026-09-24/`，移除原 Linux 绝对路径。
- 9 月 28 日 Python 输出路径改为可传入路径；默认写到脚本旁 `generated/data.csv`，不依赖运行目录。
- 9 月 30 日 Python 说明修正为实际使用的确定循环序列，功能保持不变。
- 9 月 29 日的四处英文注释翻译为中文，程序行为保持不变。
- 旧 README 的详细实验说明归入 9 月 30 日目录，历史终端记录保留原样，当前复现命令更新为新路径。
- 旧样例与其余练习内容保留，不新增未来学习任务。

## 验证记录

验证时间：2026-10-11。实际环境为 Windows、CMake 4.4.0、Visual Studio 2022、MSVC 19.44.35228.0，构建配置为 Debug。本次未在 Ubuntu 上重新构建。

| 检查 | 实际结果 |
| --- | --- |
| 迁移前基线 | 原有 12 个目标全部构建成功；仅为比较在基线中指定 UTF-8 编译参数 |
| 迁移后构建 | 新目录下 12 个原目标全部构建成功 |
| 普通练习输出对照 | 10 个未改变读写位置的目标，输出、错误输出与退出码和基线一致 |
| CSV 正常、零均值、空文件 | 实际退出码均为 0，统计结果符合预期 |
| CSV 非法数字、缺文件、缺参数 | 实际退出码均为 1，诊断符合预期 |
| CSV 基线对照 | 上述六个场景行为一致；使用方式中程序自身路径按新构建位置归一化 |
| RAII 文件输出 | 带空格的指定输出目录写出五个文件，内容与历史样例一致；四组非空数据保存成功，一组空数据按原逻辑返回失败 |
| RAII 默认路径与错误分支 | 默认输出到启动目录下的 `generated/2026-09-24/`；输出目录位置被普通文件占用时，实际退出码为 1 |
| Python 统计脚本 | 输出与迁移前一致 |
| Python CSV 脚本 | 指定路径生成的数据与统计输出和原脚本一致；从其他工作目录启动时，默认路径仍有效 |
| CSV 三种规模 | 实际生成并分析 10、100、1000 条记录，符合 `i % 10`；均得到最大值 9、最小值 0、平均值 4.5 |
| 原文件内容保留 | 25 个仅移动的源码、脚本、数据和环境文件内容一致，比较时归一化文本换行 |
| 文档与忽略规则 | 九个本地文档链接有效；构建产物和生成数据被忽略 |

用于本次对照的临时文件位于忽略目录 `build/verification/`，原始验证记录保存在其中的 `results.json`。迁移前二进制位于 `build/baseline/Debug/`；该目录的生成配置引用旧源码路径，仅用于本次基线对照，不作为后续构建入口。继续使用根 README 中的 `build/debug/`。

本次验证确认目录迁移和读写路径调整的行为，不替代所有历史练习的完整正确性审查。CSV 空行、表头、非有限数字等已知边界仍见当天 README。
