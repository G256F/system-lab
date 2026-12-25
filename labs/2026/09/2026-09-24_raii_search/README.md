# 2026-09-24：RAII、文件输出与二分查找

此目录按原任务日期归档现有练习；迁移日期为 2026-10-11。构建通过不等同于当天的学习目标或全部行为验证已经完成。

## 构建与运行

以下命令从仓库根目录执行，先按根 README 完成配置。

```bash
cmake --build build/debug --config Debug --target day_260924_1
cmake --build build/debug --config Debug --target day_260924_2
cmake --build build/debug --config Debug --target day_260924_3
```

Ubuntu / Bash 的运行示例：

```bash
./build/debug/bin/day_260924_1
./build/debug/bin/day_260924_2
./build/debug/bin/day_260924_3
```

Windows / PowerShell 的程序位于 `build/debug/bin/Debug/`，文件名加 `.exe`。

## 文件输出

`day_260924_2` 默认创建 `generated/2026-09-24/` 并写入 `sample_0.txt` 至 `sample_4.txt`。也可通过第一个命令行参数指定输出目录。生成文件不会覆盖本目录的 `fixtures/` 历史样例。空数据的保存失败是练习中的预期分支，不能将每条保存结果都当作成功。

## 回溯

原日期目标名和已有源码文件名保留。使用 Git 查看修改过程；单个文件移动前的记录可用 `git log --follow -- <文件路径>` 查看。新增修复写入提交记录；新的实验目标再建立新的日期目录。
