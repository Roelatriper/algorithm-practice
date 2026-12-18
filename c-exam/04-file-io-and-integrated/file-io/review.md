# 复盘：纯 C 第 4 单元（A）——纯 C 文件 I/O 与整行读取专项

- 日期：2026-12-18
- 最终通过稿：`attempts/edited-2026-12-18-1946.c`（首稿 `attempts/attempt-2026-12-18-1946.c` 3070 字节完整保留）
- 用时：首稿约 **60 分钟**（含自主调试修复 `fprintf` 返回值判断）；首轮订正与自测约 **34 分钟**，终轮修 `n > 0` 与补测约 **8 分钟**
- 最高提示等级：**4**（写前 3 问独立答对 `fopen`/`freopen` 区别与 `fscanf(...) == 3`/`fgets(...) != NULL` 循环思路，教师补清 `while (!feof)` 滞后、`int` 接 `EOF` 256+1 冲突及 `fclose(NULL)` 崩溃；首稿中段 4 级定位第 82 行 `scanf == 3` 逻辑写反；首稿全稿 4 级定位 6 处区域；订正中段 4 级定位 4 处单行滑错；终轮学生空文件自测亲手抓出 `SAVE ERROR`，教师 4 级定位第 73 行 `if (n <= 0) goto flag;` 误入出错分支）

## 已经做对

- 写前诊断准确区分 `fopen`（独立 `FILE *` 句柄，适合多文件/工程读写）与 `freopen`（重定向 `stdin`/`stdout`，适合单文件竞赛 IO），并先一步知道用 `fscanf(...) == 3` 和 `fgets(...) != NULL` 控制循环。
- **独立调试能力明显抬升**：首稿初期靠临时 `printf` 打印返回值，**自己发现并修对** `fprintf` 返回的是写入字符数（出错判定 `< 0` 而非 `!= 3`），随后又在自测阶段**主动构造空文件输入亲手抓出 `SAVE ERROR` 缺陷**，且主动测试了 `/dev/null`、无权限路径 `/dev/sample_out.txt` 及输出文件回读闭环（`.build/sample_out.txt` 喂回得 `STATS 57 4 / LOADED 3 / SAVED 3`）。
- 严格 ISO C99（`-Wall -Wextra -Werror -pedantic -Wvla`）首稿与订正稿均一次零警告过编；`analyze_text_file` 始终坚持 `int ch = fgetc(fp)` 一次通过 `0xFF` 字节陷阱；所有公开入口均具备 `NULL` 与越界防御，且 1500 次连续文件操作零句柄泄漏、零 `fclose(NULL)`。

## 暴露的关键错误与最小反例

1. **条件方向与返回语义倒置（首稿第 82 行、订正中段第 33/73 行）**：
   - 首稿 `if (scanf(...) == 3)` 把成功读满 3 项判成 `INVALID INPUT`（应为 `!= 3`）；
   - 首稿初版一度写成 `fprintf(...) != 3`（后自主排查改为 `< 0`）；
   - 订正中段 `analyze_text_file` 写反 `if (last_char == '\n')`（导致末行无换行反倒少算 1 行）；
   - 订正中段 `save_gradebook` 混用 `goto flag;` 使写错也返回 `0`，改 `flag:` 返回 `-1` 后残留 `if (n <= 0) goto flag;` 导致合法保存 0 条记录误报 `SAVE ERROR`。
   - **最小反例**：空文件 `0` 字节输入时 `pass_count == 0`，触发 `save_gradebook` 返回 `-1` 报 `SAVE ERROR`（应返回 `0` 并输出 `STATS 0 0 / TITLE  / LOADED 0 / SAVED 0`）。
2. **`fgets` 放在循环外 / 未检查 `fgets != NULL`（首稿第 51 行、订正中段第 53 行）**：
   - 首稿把 `fgets` 写在 `while (count < max_n)` 外导致第 2 行被重复解析 1000 次；首轮搬进循环内仍漏判 `fgets(...) != NULL`，文件读到尾后 `line` 保留最后一行 `"104 Dave 60"` 被重复解析 997 次。
   - **最小反例**：官方 4 条记录样例输出 `LOADED 1000`、`SAVED 999`。
3. **字符串边界与循环推进细节（首稿第 14/29/104 行、订正中段第 15 行）**：
   - 首稿 `strip_newline` 漏判 `'\0'`，订正首轮改从尾部剥又误从 `s[len]`（即 `'\0'`）开始而非 `s[len - 1]`，导致标题 `\n` 未剥掉；
   - 首稿 `analyze_text_file` 漏初始化 `*out_lines = 0;` 且无条件 `+1`；
   - 首稿 `main` 过滤循环把 `p++` 放进 `if` 分支内，遇到不及格记录就会死循环。
4. **未阻塞细节备忘**：
   - `save_gradebook` 第 83 行正常退出未检查 `if (fclose(fp) != 0) return -1;`；`strip_newline` 第 14 行保留了冗余的 `if (len >= 0)`（`size_t` 无符号恒真）；终轮学生未在终端补贴空文件复跑与 `INVALID INPUT`（均已由教师 E2E 验证通过）。

## 独立验收结果

- 编译：`clang -std=c99 -Wall -Wextra -Werror -pedantic -Wvla`（ASan/UBSan 与 `-O2` 双跑）零警告、零报错。
- **独立拆分与句柄泄漏追踪验收**（`.build/u4a/test_u4a.c`，ASan/UBSan）：
  - `strip_newline`：`NULL`、`""`、`"\n"`、`"\r\n"`、Unix/Windows 换行、无换行、多重尾部换行全部通过；
  - `analyze_text_file`：`NULL`/不存在文件防御、空文件（`0, 0`）、单行无换行（`3, 1`）、单行带换行（`4, 1`）、双行末行无换行（`3, 2`）、纯换行（`2, 2`）、**`0xFF` 字节陷阱**（`{ 'A', 0xFF, 'B', '\n', 'C' }` 得 `5, 2`，验证未被截断为 `EOF`）全过；
  - `load_gradebook`：`NULL`/负值防御、空文件（`title=""` 返回 `0`）、仅标题无换行、Windows `\r\n` + 空行 + 残缺行 + 负分 + 末行无换行、`max_n == 0` 传 `arr == NULL`（仍正确读标题返回 `0`）、`max_n` 截断与尾部哨兵零越界全过；
  - `save_gradebook` 与读回闭环：`NULL`/不可写路径防御、`n == 0 && arr == NULL` 零 UBSan、存盘读回逐字段一致，**连续 500 轮三函数压测共 1500 次 `fopen` / 1500 次 `fclose` / 0 次 `fclose(NULL)`**。
- **端到端 CLI 验收**（6 组）：官方样例 `stdout` 与输出文件逐字节一致、空文件（`STATS 0 0 / TITLE  / LOADED 0 / SAVED 0`）、非法 `stdin`（单参数与空输入 → `INVALID INPUT`）、缺失输入文件（`OPEN ERROR`）、不可写输出路径（`SAVE ERROR`）、输出文件再喂回读回闭环逐字节一致（`cmp -s` 零差异）。

## 复查计划

- 本次属提示 4 订正通过，不记独立过关。
- **24 小时闭卷重写**：最早 **2026-12-19 22:46**（重点检验零提示一次写对 `while (count < max_n && fgets(...) != NULL)`、`strip_newline` 从 `len - 1` 倒剥、`int ch = fgetc(fp)` + 末行无换行统计、以及 `save_gradebook` 成败分流与 `fclose` 返回值检查；按 12-18～12-21 收官排期直接融入明天第 4 单元 B 综合程序与 12-20 限时模拟验收）。
- **下一项纯 C 内容（12-19）**：**第 4 单元（B）综合记录程序串联**（文件加载 + 单链表有序插删查释 + 手写排序 + 回写保存，顺带闭卷验第 2 单元单链表与第 3 单元排序）。
