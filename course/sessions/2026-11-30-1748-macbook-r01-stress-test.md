# 课程记录：R01 自主对拍训练完成（11-27 中断接续 + 11-30 闭环验收）

- 日期时间：2026-11-27 19:51 ～ 22:02（中途中断未落盘，已回查会话接续）；2026-11-30 14:12 ～ 17:48
- 设备：MacBook
- 当前阶段：R01 到期复查包 · 自主对拍训练（载体为 10-27 二分变式「第一个不小于询问值的位置」）
- 本次目标：独立搭建三件套（`gen`、`brute`、`fast`）与一条通用 POSIX `sh` 终端对拍命令，覆盖单元素、重复值与范围外询问；正常版跑通 300 组后，在副本中故意改坏一处二分边界并拍出可复现反例

## 学生作答与证据

- 独立用时：跨 11-27 晚与 11-30 下午分段完成；学生未单独报精确纯编码时长（不从消息间隔推算）。
- 最高提示等级：4
  - 热身手推 `[2, 5, 5, 8]` 询问 `1, 5, 6, 9` → `1, 2, 4, -1`：0（方向完全纠正，能说明 `x > a[n]` 返回 `-1`）。
  - 二分待测解 `fast.cpp` 重写：0（独立写出无多余变量的干净版本）。
  - 暴力参考解 `brute.cpp` 排错：4（定位第 21～26 行 `ans[i] = -1` 却打印 `ans[i] + 1` 变成 `0` 的错误，学生独立修复）。
  - 数据生成器 `gen.cpp` 排错与分布补齐：4（指出 `tmp_3[tmp]` 越界、`seed` 范围限制与未初始化分支、循环内少打询问以及重复值应加在数组而非询问上，学生独立改通）。
  - 终端对拍脚本 `.build/r01/stress.sh` 排错：4（首次写 POSIX `sh` 脚本，讲解 `do`/`done`/`if`/`fi`、`./`、`<`/`>`、`diff -q` 与通用 Linux/Unix 语法，学生独立修改并跑通）。
  - 故意改坏边界与抓虫：1（首次在 `fast.cpp` 加 `rand() % 5 == 0` 概率 `+1` 被指出非确定性边界错，随后复制 `fast_buggy.cpp` 改为 `while (left < right)` 独立拍出 `seed 1` 完整现场并准确说明原因）。
- 完成情况：
  - 学生运行官方样例，`brute` 与 `fast` 均输出 `2, 5, 1, -1`。
  - 学生运行 `gen 3 / 4 / 5 / 6`，验证单元素（`n = 1` 覆盖 `< / == / >`）、小值域重复值（`[-1, 2]`）与范围外/端点询问三类分布合规。
  - 学生在 `.build/r01` 下执行 `sh stress.sh`（通用 POSIX `sh`），正常版 `fast` 300 组全过（输出 `AC.:)`）。
  - 学生在副本 `fast_buggy.cpp` 将 `while (left <= right)` 改为 `while (left < right)`，运行 `sh stress.sh` 在 `seed 1`（`3 6 / -1 1 2 / -1 -2 3 -2 0 2`）立刻报 WA 并完整打印待测输出、暴力输出与输入参数；口述原因为「没看左右区间相等的情况」。
  - 教师独立严格验收：`fast.cpp`、`brute.cpp`、`gen.cpp` 均通过 `-std=c++03 -Wall -Wextra -Werror -fsanitize=address,undefined` 零警告编译；4 组固定边界（含 10-27 测试 1/2、全相等数组与 `±1e9`）、学生 `gen` 500 组随机对拍、`n = q = 100000` 上限规模与 `seed 1` 复跑全部通过。
  - 待学生顺手在本地对 `seed 1` 补跑一遍正常 `./fast/fast < ./in.txt`、将 `stress.sh` 切回正常 `fast` 并清理根目录误生成的 `in.txt`/`diff_*.txt`。
- 相关文件：
  - `problems/course/016-binary-search/variants/2026-10-27-first-at-least/attempts/attempt-2026-10-27-1712.cpp`（原作答，保持未动）
  - `problems/course/016-binary-search/variants/2026-10-27-first-at-least/tests/fast.cpp`（正常二分版）
  - `problems/course/016-binary-search/variants/2026-10-27-first-at-least/tests/brute.cpp`（线性扫描暴力版）
  - `problems/course/016-binary-search/variants/2026-10-27-first-at-least/tests/gen.cpp`（三模式命令行种子生成器）
  - `problems/course/016-binary-search/variants/2026-10-27-first-at-least/tests/fast_buggy.cpp`（故意改坏 `while (left < right)` 副本）
  - `problems/course/016-binary-search/variants/2026-10-27-first-at-least/tests/r01-stress-test-2026-11-30.md`（R01 对拍训练完整记录）
  - `course/STUDENT_PROFILE.md`（新增学生偏好：命令行与脚本教学统一采用通用 Linux/Unix POSIX 语法）

## 诊断

- 已经做对：
  - 10-27 遗留的「查询小于最小值误判无解」语义问题已彻底纠正，热身手推与 0 提示重写的 `fast.cpp` 均一次正确。
  - 理解了命令行传 `seed` 实现确定性复现的原理（能说出第 47 组 WA 时单独用 `./gen 47` 复现）。
  - 能够按单元素、小值域重复值、范围外/端点询问分模式构造小规模可读输入。
  - 独立改通通用 POSIX `sh` 对拍脚本，并在 `fast_buggy.cpp` 注入真实边界错后一眼定位 `left == right` 漏查。
- 第一处关键错误：
  - `brute.cpp` 首稿无解存 `-1` 却打印 `ans[i] + 1`（输出 `0`），且改完源码后一度未重编直接以为通过。
  - `gen.cpp` 首稿第 56 行 `tmp_3[tmp]` 越界、后续稿 `seed % 3` 条件分支遗漏 `0` 和 `3` 导致 `redirector` 未初始化，以及曾误用 `k < (range && ...)` + `times += range` 导致 `gen 4` 少输出询问。
  - `stress.sh` 首次写 Shell 脚本时每行重复写 `do`、漏 `fi`、漏 `./` 与空格。
  - 故意改坏环节初稿写成 `rand() % 5 == 0` 概率 `+1`（非确定性边界错，且误用 C++11 `nullptr`）。
- 错误类别：实现 + 边界 + 调试（工具链与测试构造）
- 最小反例：
  - 官方样例第 4 问 `x = 10`：暴露 `brute.cpp` 首稿输出 `0` 而非 `-1`。
  - `gen 4`（修前）：`4 5 / -4 46 55 58 / -12 58`，暴露询问数量与 `q = 5` 不符。
  - `seed 1`（`3 6 / -1 1 2 / -1 -2 3 -2 0 2`）：击穿 `fast_buggy.cpp` 的 `while (left < right)`，查询 `-1/-2` 漏查 `a[0]`、查询 `2` 漏查 `a[2]` 误返 `-1`。

## 掌握变化

- 新掌握：无（R01 自主对拍训练作为验证方法专项**已完成**；二分查找本身已补齐真实运行、正确语义与 500 组回归证据，但 11-26 CCPC L 题压力下仍出现二分边界错，待 12-03 后 L 题延迟重写或独立新题迁移后再评定专题掌握）。
- 仍在学习：
  - 改完源码后立即重编、看清真实终端输出再下结论的习惯。
  - 写生成器时校验输出数量与题目格式严格一致、先加 `-fsanitize=address,undefined` 排越界与未初始化变量。
  - 通用 Linux/Unix Shell 脚本基础（`sh` 语法、`diff`、重定向）。
- 需要延迟复习：
  - 2026-12-03 后：CCPC L「均衡切割」不看笔记延迟重写（同时检验二分边界稳定性）。
  - 后续适合用小规模暴力互验的新题，由白衣先用今天这套对拍流程自测再报自主测试。

## 下一步

1. **R01 收尾清理（学生自操作，约 2 分钟）**：在 `.build/r01` 下用正常版 `./fast/fast < ./in.txt` 复跑 `seed 1` 反例（预期 `1 1 -1 1 2 3`），清理仓库根目录误生成的 `in.txt`、`diff_fast.txt`、`diff_brute.txt`，然后 `git add` / `commit` / `push` 同步。
2. **下次课进入下一顺位（二选一）**：
   - **CCPC 荆州站赛后剩余复盘**：I 题独立重做后逐行诊断、K 题复盘，以及补齐 `results.md` 中的个人各题用时与提交归属；或
   - **按课表第 7 周推进主线**：清理 012（029 自主测试补证与 030）或开启 013 并查集第 1 课次（12-03 后顺带插入 L 题 7 天延迟重写）。
