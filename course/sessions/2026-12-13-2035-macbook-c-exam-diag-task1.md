# 课程记录：纯 C 考前首练诊断 Task 1（结构体数组指针排序与去重）

- 日期时间：2026-12-13 17:54 ～ 20:35（含中断）
- 设备：MacBook
- 当前阶段：考试繁忙周（12-13 ～ 12-22 冲刺纯 C99 闭卷上机）· 首练诊断 Task 1 完成
- 本次目标：完成 `c-exam/01-diagnostic-array-and-list/task1-array/` 写前 3 问核对、独立编码、指针概念纠偏与独立拆分验收

## 学生作答与证据

- 独立用时：
  - 首稿 `c-exam/01-diagnostic-array-and-list/task1-array/attempts/attempt-2026-12-13-1758.c`：约 **50 分钟**（17:58～18:48，含 `scanf` 编译报警提问）；
  - 订正 `edited-2026-12-13-1758.c` 与 `edited-2026-12-13-1758-v2.c`：19:38～20:35（含指针概念追问与自主反例排查）。
- 最高提示等级：**4**（1 级解释 `scanf` 字符数组去 `&` 与 `%31s`；讲清 `swap_equipment` 指针解引用与 `*w = *r` 双指针原地压缩；4 级定位结构体契约、`arr + 1` 起点错位、循环体内多余 `r++` 与第三关键字大括号嵌套）。
- 完成情况：
  - 写前 3 问：准确答出同组 `power` 升序应保留最后一条、职责分离；纠偏 `n = 0` 应输出 `SORTED:` 与 `DEDUP_COUNT: 0` 两行而非无输出。
  - 首稿与一轮订正暴露出纯 C 指针最关键盲区：先后将 `swap_equipment` 写成 `Equipment *tmp = a;`（只存地址不存值）与 `a = b; b = &tmp;`（只改局部指针形参，还试图用 `static` 延长 `&tmp` 寿命）；经图解“改便签 `a` vs 改盒子 `*a`”与双指针原地覆盖后彻底修通。
  - 二轮订正时，白衣**自主构造反例** `4 / 1 B 1, 2 C 2, 2 B 3, 3 A 3` 拍出 `deduplicate_keep_max` 跳格错误，4 级点出循环体内多余 `r++` 后立刻修通。
  - 独立验收：`edited-2026-12-13-1758-v2.c` 通过 `clang -std=c99 -Wall -Wextra -Werror -fsanitize=address,undefined`，端到端样例/边界全过；独立测试程序分别单独调用 `swap_equipment`、`selection_sort_equipment` 与 `deduplicate_keep_max`（直接喂预排序数组并检查返回值 `m` 与 `arr[0..m-1]`）+ 300 组随机压力对拍（含 `n=0, 1, 100`）全部通过。
- 相关文件：
  - `c-exam/01-diagnostic-array-and-list/task1-array/attempts/attempt-2026-12-13-1758.c`（首稿，完整保留）
  - `c-exam/01-diagnostic-array-and-list/task1-array/attempts/edited-2026-12-13-1758.c`（一轮订正）
  - `c-exam/01-diagnostic-array-and-list/task1-array/attempts/edited-2026-12-13-1758-v2.c`（最终通过版）
  - `c-exam/01-diagnostic-array-and-list/task1-array/review.md`（新建 Task 1 复盘）

## 诊断

- 已经做对：选择排序框架与两级关键字方向一次写对；1 级提醒后稳定做到 C99 零警告；具备内存生命周期警觉与复杂度直觉；能自主构造 4 条记录反例定位漏项 bug。
- 第一处关键错误：`swap_equipment` 混淆指针地址与解引用值（首稿 `Equipment *tmp = a`，二稿 `a = b; b = &tmp`）；随后 `deduplicate_keep_max` 暴露结构体契约违背、双指针 `arr + 1` 起点越界与多余 `r++`。
- 错误类别：指针概念 / 函数契约 / 边界。
- 最小反例：官方样例击穿 `swap_equipment`；`n = 2` 同名 (`1 A 10`, `2 A 20`) 击穿 `arr + 1` 起点误留最小值；学生自造 `4 / 1 B 1, 2 C 2, 2 B 3, 3 A 3` 击穿多余 `r++`。

## 掌握变化

- 新掌握：无（纯 C 考前支线单列验收；Task 1 属提示 4 订正通过，待隔日闭卷重写）。
- 仍在学习：纯 C99 指针操作（`a` vs `*a`、双指针原地压缩、函数契约与返回值）；竞赛主线 014 待 `037` 闭卷重写。
- 需要延迟复习：
  - **已解锁**：`037` 24 小时闭卷重写（2026-12-13 19:46 已解锁）；CCPC L「均衡切割」7 天延迟重写（12-03 18:52 已解锁）。
  - **即将解锁**：纯 C Task 1 24 小时闭卷重写（最早 **2026-12-14 20:35**）。

## 下一步

1. 完成首练诊断另一半：**Task 2（单链表尾插建表 + 原结点指针查找 + `free_list`）**（`c-exam/01-diagnostic-array-and-list/task2-list/statement.md`），摸清 `malloc` / `->` / `NULL` 实测基线，随后校准 12-14 ～ 12-21 考前节奏。
2. 考试繁忙周竞赛维持：择时完成已解锁的 `037` 24 小时闭卷重写（放 `reviews/`）；`015` 新课仍顺延至 12-23 起补回。
