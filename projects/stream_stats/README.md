# stream_stats · 第 1 至 5 周

这里是日课的工作目录。起点是 [9 月 30 日的 CSV 练习](../../labs/2026/09/2026-09-30_csv_stats/README.md) 的副本。后续直接修改这里的代码，随时可以回到 `labs/` 查看当时的程序和调试记录。

## 第 1 天先跑两份样例

在仓库根目录执行一次 `cd projects/stream_stats`。如果已经能看到 [src/main.cpp](src/main.cpp)、[fixtures/](fixtures/) 和 [CMakeLists.txt](CMakeLists.txt)，就从下面选择自己使用的平台。后续命令都在本目录执行。

使用 CMake 3.23 或更新版本及支持 C++17 的编译器。Windows 示例使用 Visual Studio 2022 的 C++ 构建工具，Ubuntu 示例使用单配置生成器。

### Windows / PowerShell

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
.\build\Debug\csvstats.exe fixtures/data.csv
.\build\Debug\csvstats.exe fixtures/data2.csv
```

### Ubuntu / Bash

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
./build/csvstats fixtures/data.csv
./build/csvstats fixtures/data2.csv
```

### 怎样看结果

每次运行先看最后一行。把数字记下来，拆分文件后再次构建，用同样的输入比较两次结果。

| 输入 | 有结果 | 最大值 | 最小值 | 平均值 |
| --- | --- | ---: | ---: | ---: |
| [data.csv](fixtures/data.csv) | Yes | 9 | 0 | 4.5 |
| [data2.csv](fixtures/data2.csv) | Yes | 2 | −2 | 0 |

`data2.csv` 里的三个数是 −2、0 和 2，平均值为 0 也有结果。`data1.csv` 含有 `12abc`，起始版本会报错并退出。`null.csv` 是零字节文件。不同日期的课程会逐步改变坏行处理规则，以上只描述起始版本。

## 文件放在哪里

| 位置 | 用途 |
| --- | --- |
| `src/main.cpp` | 现有的单文件程序，第一天从这里拆出 `src/stats.cpp` |
| `include/` | 第一天自己写 `stats.hpp`，声明对外提供的类型和函数 |
| `tests/` | 第二周添加自动测试 |
| `fixtures/` | 7 份固定输入，保留作前后对照 |
| [tools/generate_data.py](tools/generate_data.py) | 原版循环数字生成器。第二周另写 `tools/verify.py` 做独立核对 |
| [docs/benchmark.md](docs/benchmark.md) | 第二周和第五周的测量记录 |
| `build/`、`build-perf/`、`generated/` | 本机编译产物、性能测试版本和临时数据，按需生成 |

第一天开始时 `include/` 和 `tests/` 只有占位文件。在相应课程添加代码即可。代码、样例和测试跟随同一个项目迭代，个人学习记录放在 [仓库日志目录](../../docs/learning_log/README.md)。
