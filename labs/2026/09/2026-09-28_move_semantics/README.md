# 2026-09-28：拷贝、移动、所有权与 Python CSV

此目录按原任务日期归档现有练习；迁移日期为 2026-10-11。构建通过不等同于当天的学习目标或全部行为验证已经完成。

## 构建与运行

以下命令从仓库根目录执行，先按根 README 完成配置。

```bash
cmake --build build/debug --config Debug --target day_260928_1
cmake --build build/debug --config Debug --target day_260928_2
cmake --build build/debug --config Debug --target day_260928_3
cmake --build build/debug --config Debug --target day_260928_4
```

Ubuntu / Bash 的运行示例：

```bash
./build/debug/bin/day_260928_1
./build/debug/bin/day_260928_2
./build/debug/bin/day_260928_3
./build/debug/bin/day_260928_4
```

Windows / PowerShell 的程序位于 `build/debug/bin/Debug/`，文件名加 `.exe`。

## Python CSV 练习

从仓库根目录运行：

```bash
python3 labs/2026/09/2026-09-28_move_semantics/day_260928.py
```

默认输出到脚本旁的 `generated/data.csv`，不依赖启动目录；也可传入输出文件路径。脚本会创建输出父目录。`fixtures/data.csv` 是保留的历史样例，不会被默认运行覆盖。

## 回溯

原日期目标名和已有源码文件名保留。使用 Git 查看修改过程；单个文件移动前的记录可用 `git log --follow -- <文件路径>` 查看。新增修复写入提交记录；新的实验目标再建立新的日期目录。
