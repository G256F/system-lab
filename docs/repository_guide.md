# 仓库使用指南

## 按项目写代码，按周次记进度

整个 `system-lab` 共用一份 Git 历史。第 1 至 5 周在 [projects/stream_stats](../projects/stream_stats/README.md) 里持续修改程序。每天从上次提交接着做，保留原有的 [9 月 30 日练习](../labs/2026/09/2026-09-30_csv_stats/README.md) 供对照。

| 要做的事 | 从仓库根目录看，放在哪里 |
| --- | --- |
| 连续多周的项目 | `projects/<项目名>/` |
| 独立验证一个问题 | [experiments/](../experiments/README.md) |
| 练习数据结构与算法 | [algorithms/](../algorithms/README.md) |
| 复习原来的程序和调试记录 | `labs/年/月/日期_主题/` 和 `labs/undated_sum/` |
| 查阅历史环境 | [docs/environment/](environment/) |
| 记当天的结果、疑问和下一步 | [docs/learning_log/](learning_log/README.md) |
| 写阶段总结和复现说明 | [docs/reports/](reports/README.md) |

手册里的 `src/`、`include/`、`fixtures/`、`tools/` 和 `docs/benchmark.md` 都相对于当前项目。比如打开仓库里的 `projects/stream_stats/docs/benchmark.md` 就能找到统计项目的测量表。

## 一次日课怎样提交

`W01D01` 表示第 1 周周一，`W02D05` 表示第 2 周周五。周次跟随学习进度。周一的工作分两天完成，也可以沿用同一个编号。

下面以完成第一天拆分为例，在仓库根目录执行。先看改动，只暂存实际完成的文件。有额外日志时单独加入对应文件。

```bash
git status --short
git diff
git add -- projects/stream_stats/CMakeLists.txt projects/stream_stats/src/main.cpp projects/stream_stats/include/stats.hpp projects/stream_stats/src/stats.cpp projects/stream_stats/README.md
git diff --cached
git commit -m "W01D01 拆分 CSV 统计程序并建立 CMake 库"
git push origin main
```

提交前先按项目 README 运行样例，确认结果符合当日要求。阶段验收通过后可以用 `stage-01-complete` 这样的标签标记对应提交。源码保留一份，旧版本从 Git 中查找。

## 在 Windows 与 Ubuntu 之间切换

先在原机器提交并推送。到另一台机器后进入实际克隆目录，用下面两条命令确认所在分支和远端。目录名可以不同。

```bash
git status --short --branch
git remote -v
```

确认当前为 `main`、工作区干净、`origin` 指向 `G256F/system-lab` 后执行 `git pull --ff-only origin main`。如果 Git 报分支已经分叉，先检查两边的提交。每台机器分别构建，`build/`、`build-perf/` 与 `generated/` 都留在本机。

## 找回以前的代码

```bash
git log --oneline -- projects/stream_stats
git log --follow -- labs/2026/09/2026-09-30_csv_stats/main.cpp
```

第一条查看现在的项目，第二条追溯旧练习移动前的历史。其他旧文件可查 [迁移对照表](layout_migration.md)。

## 添加新项目

学到相应周次时再创建目录。在项目自己的 README 中写明构建、运行和验证命令。可独立编译的 C++ 项目需要加入全仓库构建时，在根 `CMakeLists.txt` 里加对应的 `add_subdirectory(...)`。CUDA 实验单独配置，确保没有 CUDA 的机器仍能构建 C++ 练习。推理阶段把上游 `llama.cpp` 源码放在仓库外，项目内只保留复现所需的版本号、脚本、补丁和测量结果。
