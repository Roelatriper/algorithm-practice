# 课程记录：纯 C 第 4 单元（A）——纯 C 文件 I/O 与整行读取专项（完成验收）

- 日期时间：2026-12-18 19:24 ～ 22:46
- 设备：MacBook
- 当前阶段：考试繁忙周（12-13 ～ 12-22 冲刺纯 C99 闭卷上机）· 纯 C 支线第 4 单元（A）完成验收
- 本次目标：启动并完成纯 C 第 4 单元（A）`c-exam/04-file-io-and-integrated/file-io/`（`fopen`/`fclose` 判空、`int` 接 `fgetc` 判 `EOF`、`fgets` 读含空格整行与剥 `\r\n`、`sscanf` 返回值过滤、空文件/空行/末行无换行处理、结构体存盘与读回）的写前诊断、独立编码、订正自测与独立拆分/句柄追踪验收

## 学生作答与证据

- 独立用时：首稿约 **60 分钟**（学生报告，含自主打印调试修复 `fprintf` 返回值判断）；首轮订正与自测约 **34 分钟**（学生报告），终轮修 `n > 0` 与补测约 **8 分钟**
- 最高提示等级：**4**（写前 3 问独立答对 `fopen`/`freopen` 区别与 `fscanf(...)==3`/`fgets(...)!=NULL` 循环条件，教师补清 `while (!feof)` 滞后、256+1 字节与 `EOF` 冲突、`fclose(NULL)` 未定义行为，并给首次出现的文件 API 速查；首稿中段 4 级指出第 82 行 `scanf == 3` 判反；首稿全稿 4 级定位 6 处错误区域；订正中段 4 级定位 4 处单行滑错；终轮学生空文件自测抓出 `SAVE ERROR` 后，教师 4 级定位第 73 行 `if (n <= 0) goto flag;`）
- 完成情况：
  - 写前诊断：准确区分 `fopen`（独立文件指针）与 `freopen`（重定向 `stdin`/`stdout`）的考场适用场景，并知道用 `fscanf(...)==3` 与 `fgets(...)!=NULL` 控制读取；澄清了 `while (!feof)` 导致空文件脏读与非空文件末条重复、有符号/无符号 `char` 接 `EOF` 的两类失效以及 `fclose(NULL)` 崩溃。
  - 首稿 `attempts/attempt-2026-12-18-1946.c`（初建在 `tests/` 后已移回 `attempts/`，3070 字节完整保留）：严格 C99 一次零警告过编；学生在得到第 82 行 `!= 3` 纠偏后，**靠临时 `printf` 自主发现并改对 `fprintf < 0`**（从 `!= 3` 改为 `< 0`）并删掉错误的 `arr == NULL && n == 0 -> -1`；剩余主要问题为 `load_gradebook` 把 `fgets` 放在 `while` 外致重复输出 1000 次、`main` 过滤循环 `p++` 写在 `if` 内、`strip_newline` 漏判 `'\0'`、`analyze_text_file` 漏 `*out_lines = 0` 且无条件 `+1`、`save_gradebook` 留调试打印与出错漏 `fclose`。
  - 订正与自测 `attempts/edited-2026-12-18-1946.c`：首轮一次修全 `main`，但留 4 处一行滑错（`fgets` 搬进循环漏判 `!= NULL` 致末条重复 997 次、`strip_newline` 从 `s[len]` 开始未剥 `\n`、`analyze_text_file` `last_char == '\n'` 写反、`save_gradebook` `goto flag` 令写错返回 `0`）；再改后，学生**自主设计 3 组测试（`0 0 60`、`nope` 含 3 空行与末行无换行、空文件）亲手测出空文件 `SAVE ERROR`**，修复第 73 行 `if (n > 0)` 后补跑官方样例、`/dev/null`、不可写路径 `/dev/sample_out.txt`、缺失文件 `only_you` 与 `.build/sample_out.txt` 读回闭环（`STATS 57 4 / LOADED 3 / SAVED 3`）全过（途中测试空文件一度覆盖 `tests/sample_in.txt`，教师已恢复原 68 字节官方样例）。
  - 教师独立全面验收通过：严格 C99 `-Wall -Wextra -Werror -pedantic -Wvla`（ASan/UBSan 与 `-O2` 双跑）零警告；`.build/u4a/test_u4a.c` 独立拆分测试通过 `strip_newline` 全边界、`analyze_text_file` 全边界含 **`0xFF` 字节陷阱**、`load_gradebook` 含 Windows `\r\n`/空行/残缺行/`max_n == 0` 传 `NULL`/截断哨兵零越界、`save_gradebook` 含 `n == 0 && arr == NULL` 零 UBSan、存盘读回逐字段一致与 **1500 次 `fopen`/`fclose` 追踪（open=1500, close=1500, close_null=0）**；端到端 CLI 6 组（含官方样例、空文件、非法 `stdin`、`OPEN ERROR`、`SAVE ERROR`、回读闭环 `cmp -s` 零差异）全过。备注两处非阻塞细节：`save_gradebook` 正常出口未查 `fclose(fp) != 0`、`strip_newline` 残留冗余 `if (len >= 0)`。
- 相关文件：
  - `c-exam/04-file-io-and-integrated/file-io/statement.md`（新建英文题面）
  - `c-exam/04-file-io-and-integrated/file-io/tests/sample_in.txt`（新建 68 字节官方样例文件，含空行与末行无换行）
  - `c-exam/README.md`（登记第 4 单元 A）
  - `c-exam/04-file-io-and-integrated/file-io/attempts/attempt-2026-12-18-1946.c`（首稿，完整保留）
  - `c-exam/04-file-io-and-integrated/file-io/attempts/edited-2026-12-18-1946.c`（最终通过版）
  - `c-exam/04-file-io-and-integrated/file-io/review.md`（新建第 4 单元 A 复盘）

## 诊断

- 已经做对：写前准确区分 `fopen` 与 `freopen`；严格 C99 首稿零警告；能用临时打印自主查出 `fprintf` 返回值语义错误，并靠自己构造的空文件边界测试抓出最后一道 `SAVE ERROR` bug，主动演练了不可写路径与存盘读回闭环；`int ch = fgetc(fp)` 稳过 `0xFF` 陷阱且 1500 次调用零句柄泄漏。
- 第一处关键错误：第 82 行 `scanf(...) == 3` 条件写反；首稿核心文件读错在 `load_gradebook` 把 `fgets` 放循环外且首轮订正漏判 `fgets != NULL`，以及 `strip_newline` 从 `s[len]` 起剥、`analyze_text_file` `last_char == '\n'` 写反、`save_gradebook` `goto flag` 混用成功与失败出口。
- 错误类别：实现 / 边界（读循环终止与字符串下标差 1） / 控制流（成功与错误路径分流）
- 最小反例：官方 4 条样例在漏判 `fgets != NULL` 下输出 `LOADED 1000`（末条重复 997 次）；空文件在 `if (n <= 0) goto flag;` 下把合法 0 条保存错报成 `SAVE ERROR`。

## 掌握变化

- 新掌握：无（纯 C 考前支线单列验收；本次属提示 4 订正通过，待综合程序与闭卷模拟验收）
- 仍在学习：文件读取循环与返回值判定一次写准（`fgets != NULL`、`scanf != k`、`fprintf < 0`、`fclose != 0`）、字符串倒剥下标 `len - 1` 与正常/错误清理路径分流
- 需要延迟复习：
  - **已解锁**：纯 C Task 1（`12-14 20:35`）、Task 2（`12-15 17:18`）、第 2 单元单链表（`12-16 21:53`）、第 3 单元 A 归并（`12-17 16:02`）、第 3 单元 B 快排（今日 `18:09` 解锁）；竞赛 CCPC L 7 天重写（`12-03 18:52`）
  - **明日解锁**：竞赛 `014` 树七天综合迁移（**2026-12-19 19:46**）、纯 C 第 4 单元（A）文件 I/O 24 小时闭卷重写（**2026-12-19 22:46**）

## 下一步

1. **纯 C 考前支线（距 12-22 闭卷上机还剩 3 天有效训练日 12-19 ～ 12-21）**：第 4 单元（A）纯 C 文件 I/O 专项已验收收口（复盘见 `c-exam/04-file-io-and-integrated/file-io/review.md`）。明日 **12-19 推进第 4 单元（B）综合记录程序串联**（文件加载 + 单链表有序插删查释 + 手写排序 + 回写保存，顺带闭卷验第 2 单元单链表、第 3 单元排序与今日文件 I/O）→ **12-20 限时零提示英文双题全真模拟**（含文件读写/综合 + 提交物演练）→ **12-21 只复写模拟失手模块与考前防坑清单**。
2. **竞赛主线（12-23 起补回 `015`）**：`037` 闭卷重写已于 12-16 晚完成；明晚 `12-19 19:46` 解锁 **014 七天综合迁移**（视考前精力决定考前短练或 12-23 考后验收掌握）；`015 图的存储与遍历第 1 课次` 按约定 12-23 起用 `CURRICULUM.md` 机动补回；CCPC L 7 天重写择余力穿插。
