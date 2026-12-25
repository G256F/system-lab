# 2026-09-30：CSV 生成与统计

本目录记录 2026 年 9 月 30 日的“整合模拟数据小程序”：使用 Python 生成 CSV，通过 C++ 命令行程序读取并输出最大值、最小值和平均值。

## 环境要求

- CMake 3.23 或以上。
- 支持 C++17 的 C++ 编译器。
- Python 3；数据生成只使用标准库，无需安装第三方包。
- 以下命令以 Ubuntu / Bash 为例，除特别说明外均从仓库根目录执行。

如果现有环境中的 `python` 已指向 Python 3，可以将下面的 `python3` 换成 `python`。

## 相关文件

| 路径 | 用途 |
| --- | --- |
| `labs/2026/09/2026-09-30_csv_stats/main.cpp` | 命令行 CSV 读取与统计 |
| `labs/2026/09/2026-09-30_csv_stats/generate_data.py` | 按文件路径和记录数生成模拟 CSV |
| `labs/2026/09/2026-09-30_csv_stats/CMakeLists.txt` | 当天构建配置，包含 `day_260930` 目标 |
| `labs/2026/09/2026-09-30_csv_stats/fixtures/data.csv` | 正常样例：1、5、0、3、4、2、6、7、8、9 |
| `labs/2026/09/2026-09-30_csv_stats/fixtures/data1.csv` | 非法数字样例：1、12abc、3 |
| `labs/2026/09/2026-09-30_csv_stats/fixtures/data2.csv` | 零均值样例：−2、0、2 |
| `labs/2026/09/2026-09-30_csv_stats/fixtures/null.csv` | 零字节空文件 |
| `labs/2026/09/2026-09-30_csv_stats/fixtures/small.csv` | 10 条模拟记录 |
| `labs/2026/09/2026-09-30_csv_stats/fixtures/medium.csv` | 100 条模拟记录 |
| `labs/2026/09/2026-09-30_csv_stats/fixtures/large.csv` | 1000 条模拟记录 |

## 构建

```bash
cmake -S . -B build/debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug --config Debug --target day_260930
```

修改源码后，重新执行第二条构建命令，再运行程序。构建失败时，应先处理错误，避免误用旧的可执行文件。

## 数据格式

使用简单的单列 CSV：

```text
value
1
5
0
```

第一行约定为 `value`，之后每行一个数。当前 C++ 程序跳过首行，对数据行调用 `strtod` 转换；移除数据行末的 `\r` 后检查字段是否完整转换，因此能处理普通 LF 和 CRLF 数字记录。

练习只使用自己生成的模拟数据，不处理多列、带引号或字段内含逗号的通用 CSV。有效样例不在数据区域插入空行。

## 生成三种规模的数据

输出路径必须以小写 `.csv` 结尾，父目录必须存在。当天生成器的路径相对于启动命令所在目录解析，按下面的命令从仓库根目录运行：

```bash
mkdir -p generated/2026-09-30
python3 labs/2026/09/2026-09-30_csv_stats/generate_data.py generated/2026-09-30/small.csv 10
python3 labs/2026/09/2026-09-30_csv_stats/generate_data.py generated/2026-09-30/medium.csv 100
python3 labs/2026/09/2026-09-30_csv_stats/generate_data.py generated/2026-09-30/large.csv 1000
```

第 `i` 条数据为 `i % 10`，`i` 从 0 开始，因此这些数据是确定生成的循环序列，并非随机数据。运行命令会覆盖对应输出文件。

日常生成到 `generated/`，避免覆盖已提交的固定样例。Windows / PowerShell 可这样生成一份数据：

```powershell
New-Item -ItemType Directory -Force generated/2026-09-30 | Out-Null
python labs/2026/09/2026-09-30_csv_stats/generate_data.py generated/2026-09-30/small.csv 10
```

| 文件 | 数据记录数 | 含表头行数 | 最大值 | 最小值 | 平均值 |
| --- | ---: | ---: | ---: | ---: | ---: |
| `small.csv` | 10 | 11 | 9 | 0 | 4.5 |
| `medium.csv` | 100 | 101 | 9 | 0 | 4.5 |
| `large.csv` | 1000 | 1001 | 9 | 0 | 4.5 |

9 月 28 日的旧脚本已归档到 `labs/2026/09/2026-09-28_move_semantics/day_260928.py`，输出路径已随迁移调整。三规模数据仍统一使用本目录的 `generate_data.py`。

Windows / PowerShell 配置时使用 `cmake -S . -B build/debug -G "Visual Studio 17 2022" -A x64`，再执行上面的构建命令。Windows 的程序位置为 `build/debug/bin/Debug/day_260930.exe`；运行时替换下面命令中的可执行文件路径。退出码用 `$LASTEXITCODE` 检查。生成器使用 `python` 或指向 Python 3 的命令。

## 正常运行

```bash
./build/debug/bin/day_260930 labs/2026/09/2026-09-30_csv_stats/fixtures/data.csv
```

程序先显示文件与读取的记录，再输出：

```text
Have results?        Max        Min        Average
Yes                 9          0          4.5
```

终端中的制表符对齐可能不同，以数值为准。

三份生成数据可以分别输入同一个程序复测：

```bash
./build/debug/bin/day_260930 generated/2026-09-30/small.csv
./build/debug/bin/day_260930 generated/2026-09-30/medium.csv
./build/debug/bin/day_260930 generated/2026-09-30/large.csv
```

三份文件预期均为最大值 9、最小值 0、平均值 4.5。也可直接分析 `fixtures/` 中已提交的三份历史样例。生成了文件不等于已经实际运行过分析命令。

## 验证与预期结果

下表退出码是当前源码定义的预期；要取得运行证据，应在对应命令结束后立即检查 `$?`。

| 用例 | 输入 | 预期结果 | 预期退出码 |
| --- | --- | --- | ---: |
| 正常数据 | `data.csv` | 最大值 9、最小值 0、平均值 4.5 | 0 |
| 零均值 | `data2.csv` | 最大值 2、最小值 −2、平均值 0，仍显示 `Yes` | 0 |
| 非法数字 | `data1.csv` | 报告 `数据格式错误: 12abc`，不输出正常统计结果 | 1 |
| 空文件 | `null.csv` | 显示 `No`，三个统计值为 `/` | 0 |
| 缺文件 | 确定不存在的 `.csv` 路径 | 报告无法打开文件，不输出正常统计结果 | 1 |
| 缺少参数 | 不提供文件路径 | 显示使用方式 | 1 |

正常、零均值、非法数字和空文件的复现命令：

```bash
./build/debug/bin/day_260930 labs/2026/09/2026-09-30_csv_stats/fixtures/data.csv
./build/debug/bin/day_260930 labs/2026/09/2026-09-30_csv_stats/fixtures/data2.csv
./build/debug/bin/day_260930 labs/2026/09/2026-09-30_csv_stats/fixtures/data1.csv
./build/debug/bin/day_260930 labs/2026/09/2026-09-30_csv_stats/fixtures/null.csv
```

以下命令演示检查非法数字用例的退出码：

```bash
./build/debug/bin/day_260930 labs/2026/09/2026-09-30_csv_stats/fixtures/data1.csv
echo "退出码：$?"
```

确认 `labs/2026/09/2026-09-30_csv_stats/fixtures/__missing_260930__.csv` 不存在后，验证缺文件：

```bash
./build/debug/bin/day_260930 labs/2026/09/2026-09-30_csv_stats/fixtures/__missing_260930__.csv
echo "退出码：$?"
```

预期提示 `无法打开文件`，退出码为 1。不需要为了这项验证删除已有样例。

## 已有调试与验证记录

以下为迁移前保留的历史记录，记录中的旧路径不再作为当前运行入口；当前复现路径以上文为准。


截至 2026 年 10 月 10 日，核对源码版本为 [3065652](https://github.com/G256F/system-lab/commit/3065652d46b25c465bd32314ce1a9cdf856c99d1)。

- 已有实际构建及运行记录：正常数据、零均值、非法数字、零字节空文件、缺文件。
- 仓库文件内容已核对：三种规模分别有 10、100、1000 条记录，且符合 `i % 10`。
- 缺文件用例已有实际运行记录：输入不存在的 `test_file/260930/__missing_260930__.csv`，程序报告无法打开文件，符合预期；该次记录未显示退出码。
- 上述已有终端记录没有显示各用例的退出码；表中的退出码来自源码，不能当作已经采集的结果。

缺文件用例的实际运行记录：

```text
$ ./build-debug/day_260930 test_file/260930/__missing_260930__.csv
无法打开文件: test_file/260930/__missing_260930__.csv
```

结合此前的正常统计、非法数字、零均值、空文件运行记录，以及已保留的三种规模模拟 CSV，2026 年 9 月 30 日原计划的功能与异常场景验证已完成。复现说明已整理于本 README；退出码的实际采集状态单独保留，不将源码预期写成已测结果。

曾使用 GDB 定位 CRLF 解析问题：读取第一条数字时，字符串实际为 `"1\r"`，长度为 2，`strtod` 只消费数字字符，结束指针停在 `\r`。当前修正先移除行末 `\r`，再检查是否消费整个字段；不再通过长度固定加 1 来绕过检查。

CMake 的标准变量已改为 `CMAKE_CXX_STANDARD` 和 `CMAKE_CXX_STANDARD_REQUIRED`，在定义可执行目标之前设置 C++17。

## 当前边界与后续改进

- 数据区域的空行尚未拒绝：移除 `\r` 后，空字符串会被当作数值 0。应同时检查至少发生了一次数字转换；这与零字节空文件正确显示 `No` 是不同情况。
- 当前只跳过首行，尚未检查表头是否确实为 `value`。
- 尚未限制非有限数字和转换溢出；正常练习使用有限、小范围模拟数值。
- Python 生成器当前假定命令行参数齐全、记录数为非负整数、父目录存在。生成器扩展名错误会打印提示，但没有设置非零退出码。
- Python 函数说明已在迁移时修正为实际使用的确定循环序列。
- 当前源码已显式包含 `<cstdlib>`；此前关于补充该头文件的建议已完成。

这些后续改进不增加当天的编程练习数量。当天原计划的产出是文件输入、统计输出、异常验证、样例数据与复现说明；源码审查和实际运行结果分别记录。

## 2026-10-11 迁移后的复测

在 Windows、MSVC 19.44、Debug 配置下，正常、零均值、非法数字、空文件、缺文件、缺参数的退出码分别实际采集为 `0、0、1、0、1、1`，与预期一致。另实际生成并分析了 10、100、1000 条记录，三份结果均为最大值 9、最小值 0、平均值 4.5。迁移说明中的验证记录与此前未采集退出码的历史记录分别保留。
