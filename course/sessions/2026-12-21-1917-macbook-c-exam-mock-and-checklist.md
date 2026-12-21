# 课程记录：纯 C 第 5 单元——考前限时零提示英文双题全真模拟、Task 1 Hoare 快排短修与考前防坑清单

- 日期时间：2026-12-21 15:21 ～ 19:17
- 设备：MacBook
- 当前阶段：考试繁忙周（12-13 ～ 12-22 冲刺纯 C99 闭卷上机）· 考前最后一天收官模拟
- 本次目标：按正式 2 小时考试口径开展纯 C 限时零提示英文双题全真模拟（`c-exam/05-timed-mock-exam/`），随后仅针对失手模块做定向短修，并形成考前保命清单早休息迎考

## 学生作答与证据

- 独立用时：
  - 限时零提示模拟（正式时长确认 **2 小时**，学生自控 **1 小时 50 分钟**预留 10 分钟提交，实际 `15:49 ～ 17:50`）：Task 1 约 **96 分钟**（`15:49 ～ 17:25`，仅测样例）；Task 2 约 **25 分钟**（`17:25 ～ 17:50`，未写完）。
  - 赛后定向短修（仅 Task 1）：经物理模型纠偏后编出 `edited-2026-12-21-1611.c` 约 **53 分钟**（`18:02 ～ 18:55`），定位 3 处后 **6 分钟**（`19:07 ～ 19:13`）修通；学生因考前连续作战疲劳且未进晚餐，主动选择跳过 Task 1 `main` 2 处微调与 Task 2 赛后补写。
- 最高提示等级：限时模拟阶段 **0**（未在限时内完成双题）；Task 1 赛后定向短修 **4**（2 级用“体育老师分左右两队”物理模型打通 Hoare 快排 `do-while` 与先分区再递归原理，4 级定位第 51 行 `< 0` 应为 `> 0`、`deduplicate_keep_max_temp` 与 `main` 顺序，学生独立答出 `arr[i]` 与下一项不等条件后教师补齐 `i == n - 1` 短路防越界）。
- 完成情况：
  - 完成时间与提案校验（`15:21 CST` / `17:53 CST` / `19:17 CST`，无开放提案，`637456a` 为昨晚记录），确认正式考试时长为 **2 小时（120 分钟）**。
  - 新建并通过临时独立参考程序机验的模拟双题（`c-exam/05-timed-mock-exam/`，不含剧透提示，临时校验代码已清出 `.build/`）。
  - 限时零提示原稿验收：
    - Task 1（`task1-array-sort-dedup/attempts/attempt-2026-12-21-1611.c`）：归并排序 3 `while` 核心与 `print_stations` 0 提示一次全对、严格 C99 零警告；但因卡快排切归并 + 用 35 行链表做去重（100% 内存泄漏且 $O(n^2)$）耗时 96 分钟，且 `cmp_station` 符号全反（靠 `>= 0` 负负得正过样例）、注释 `swap_station`、`"SORTED: "` 多空格、`"INVALID INPUT."` 多句号。
    - Task 2（`task2-file-and-list/attempt-2026-12-21-1725.c`，保留原路径不动）：`strip_newline` 与 `find_by_id` 0 提示一次全对；暴露 `count_file_stats` 运算符优先级 4 错（`tmp = fgetc(fp) != EOF`、`*out_chars++`、`*out_lines++`、漏清零与 `prev_tmp == '\n'` 反判）、`insert_sorted` 拆 3 处 `malloc` 漏 `prev = p` 致必崩、`case 'I': Station tmp;` 在 C99 下硬报错及 `HEADER`/`LOADED` 漏 `\n`。
  - Task 1 赛后短修（`task1-array-sort-dedup/attempts/edited-2026-12-21-1611.c`）：严格 ISO C99（`-std=c99 -Wall -Wextra -Werror -pedantic -Wvla` ASan 与 `-O2` 双跑）零警告；5 个独立函数（`swap_station`、`cmp_station` 含 `INT_MIN`/`INT_MAX`、`quick_sort_stations` Hoare 原地快排 0 `malloc`、`deduplicate_keep_max_temp` 独立预排序 0 `malloc` 指针步进、`print_stations`）+ 300 组随机对拍 vs `qsort` + `n = 50000` 四模式压测（`-O2` 有序 `10.95 ms` / 逆序 `9.26 ms` / 全相等 `7.92 ms` / 随机 `12.61 ms`，0 `malloc`）全部通过。保留 `main` 2 处未改小尾巴（`PEAK_COUNT:%d` 少空格与 `malloc(0)` 护卫）及 Task 2 未补写缺口，均如实记录。
  - 交付《2026-12-22 纯 C 闭卷上机 10 条保命清单》（落盘 `c-exam/05-timed-mock-exam/review.md`）。
- 相关文件：
  - `c-exam/README.md`（补记 2 小时时长与第 5 单元目录）
  - `c-exam/05-timed-mock-exam/README.md`（新建模拟规则与可选提交物演练清单）
  - `c-exam/05-timed-mock-exam/task1-array-sort-dedup/statement.md`（新建模拟 Task 1 题面）
  - `c-exam/05-timed-mock-exam/task1-array-sort-dedup/attempts/attempt-2026-12-21-1611.c`（限时原稿，完整保留）
  - `c-exam/05-timed-mock-exam/task1-array-sort-dedup/attempts/edited-2026-12-21-1611.c`（短修版，核心 5 函数全过）
  - `c-exam/05-timed-mock-exam/task2-file-and-list/statement.md`（新建模拟 Task 2 题面）
  - `c-exam/05-timed-mock-exam/task2-file-and-list/tests/sample_in.txt`（新建模拟 Task 2 样例文件）
  - `c-exam/05-timed-mock-exam/task2-file-and-list/attempt-2026-12-21-1725.c`（限时未完原稿，完整保留）
  - `c-exam/05-timed-mock-exam/review.md`（新建模拟复盘与 10 条考前保命清单）

## 诊断

- 已经做对：归并排序 3 `while` 核心、昨日高危的 `strip_newline`、`find_by_id` 与 `print_stations` 均已达到 **0 提示一次写对**；听完“体育老师分左右两队”物理模型后迅速打通 Hoare 快排心智，实现 0 `malloc`、`n = 50000` 全相等 `7.92 ms`；主动预留 10 分钟应对难用提交机并具备卡题止损意识。
- 第一处关键错误：限时模拟下未建立 Hoare 快排物理模型且把 5 行有序数组去重绕路写成 35 行内存泄漏链表（耗时 96 分钟挤爆 Task 2）；同时暴露比较器符号反写靠负负得正过样例、`count_file_stats` 运算符优先级（`=`/`!=`、`*`/`++`）、`insert_sorted` 拆 3 处 `malloc` 忘更新 `prev` 与 C99 `case` 内直接声明变量。
- 错误类别：建模（Hoare 快排物理心智与有序数组去重洞察） / 边界与语法（比较器符号、C 运算符优先级、C99 `case` 作用域、`malloc(0)`） / 时间分配（Task 1 占时过长）
- 最小反例：独立调用 `cmp_station(&east, &north)` 在原稿返回正数而非负数；`while (tmp = fgetc(fp) != EOF)` 使 `tmp` 恒为 `1` 永远统计不到 `\n`；`*out_chars++` 移动指针导致读/写野地址；`case 'I': Station tmp;` 在 Dev-C++ `-std=c99` 编译报错。

## 掌握变化

- 新掌握：无（纯 C 考前支线单列验收；限时全真模拟未在 2 小时内双题全过，Task 1 经短修后 5 核心函数全过，Task 2 留缺口）
- 仍在学习：2 小时压力下的时间节奏控制（Task 1 ≤ 40 分钟）；纯 C 运算符优先级括号习惯（`(ch = fgetc(fp)) != EOF`、`(*p)++`）与单链表统一 1-`malloc` 模板的一次性零失误默写
- 需要延迟复习：
  - **已解锁待考后优先验收**：竞赛主线 **014 树七天综合迁移**（`12-19 19:46` 解锁，验收 014 专题掌握）、**CCPC L「均衡切割」7 天延迟重写**（`12-03 18:52` 解锁），及阶段 3 历史复查项

## 下一步

1. **2026-12-22（明天纯 C 闭卷上机，2 小时）**：考前花 2 分钟扫一遍 `c-exam/05-timed-mock-exam/review.md` 末尾的《10 条保命清单》，轻松上场、严控 Task 1 ≤ 40 分钟、留足提交打包时间。
2. **2026-12-23 起恢复竞赛主线**：优先完成已解锁的 **014 树七天综合迁移**验收专题掌握，随后新建 `lessons/15-graph-representation-and-traversal.md` 与对应练习题开讲 **015 图的存储与遍历第 1 课次**（用 `CURRICULUM.md` 机动预算补回，不删课），余力穿插 CCPC L 7 天重写。
