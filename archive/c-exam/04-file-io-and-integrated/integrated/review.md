# 复盘：纯 C 第 4 单元（B）——综合记录程序串联（文件 + 单链表 + 手写排序）

- 日期：2026-12-20
- 最终通过稿：`attempts/edited-2026-12-20-1708.c`（首稿 `attempts/attempt-2026-12-20-1708.c` 309 行 / 9126 字节完整保留）
- 用时：首稿跨度约 `17:08 ～ 20:01`（含中途吃饭、18:33～18:41 暂停及归并回忆卡点，纯编码时长未单独拆分）；订正与自测共 3 轮，跨度 `20:03 ～ 21:49`（首轮独立消警告并修通链表/排序/`RANK` 约 75 分钟，二轮定向修崩溃与清理约 11 分钟，三轮补自测并修完 `strip_newline` 与换行约 20 分钟）
- 最高提示等级：**4**（写前 3 问独立答对 `fopen` 失败前不可清表与早退内存泄漏，教师补锐 `RANK` 保持 `head` 按 `id` 升序不变量与归并两处防坑；首稿中段 2 级纠偏“归并不用循环扫是否有序”并分清归并 3 `while` 与 Hoare 快排 `do-while` 串台，3/4 级给扑克牌 3 `while` 骨架并定位 `sort_records`/`cmp_value`/`partition_range` 4 处区域；订正阶段 4 级定位 `main` 第 331 行导出数组漏 `i++`、`strip_newline` 下标差 1 / `size_t` 下溢与 `tmp--`/`--tmp`、`main` 输出/分支 4 处及 4 处内存/句柄清理防护）

## 已经做对

- **闭卷完成约 300+ 行三合一综合程序**：不翻旧代码铺完全部 8 个独立接口与 `main` 交互循环，首稿即把 `load_list_from_file`（防御判空 → `fopen` 判空 → 清理旧表 → 读标题剥换行 → `while (fgets != NULL)` + `sscanf == 3` → `fclose` → 计数）和 `find_by_id` 主干一次写顺。
- **独立消警告与结构修复能力稳步提升**：在 `edited` 首轮独立清光全部严苛 C99 编译错误/警告（`-std=c99 -Wall -Wextra -Werror -pedantic -Wvla` 零警告），自主发现原稿维护 `n++`/`n--` 易失步并改为实时遍历链表计 `n`，同时把归并排序（`cmp_value` 无减法防溢出 + 3 个 `while` + `[left, right]` 回写）在纠偏串台后一次改通并首跑即对。
- **指针遍历与边界自测意识**：在 `RANK` 正确改用 `const Record *np` 指针遍历打印；自主实测 `/dev/null` 0 字节空文件输入、全删空至 `EMPTY`/`SAVED 0`（零 UBSan）与不可写输出路径 `/dev/1.txt` 触发 `SAVE ERROR`。

## 暴露的关键错误与最小反例

1. **归并排序 vs Hoare 快排概念串台（考前高价值排雷）**：
   - 闭卷回忆归并时一度认为需要先“循环扫区间是否有序”，随后把 12-17 写的 Hoare 快排（`pivot = arr[mid]`、`do-while`、`j--`）混进归并的 `partition_range`，且 `mid` 误写成 `left + (left + right) / 2`、主次关键字写成先 `id` 后 `score`、`sort_records` 漏 `free(tmp)` 与右端 `n - 1`。
   - **最小反例**：任意 `n >= 2` 未排序数组在 `mid = left + (left + right) / 2` 下越界递归，或混用 `mt` 基准导致合并漏元素/乱序。
   - **考前口诀固化**：归并 = 先递归到 `left >= right`（单元素天生有序）+ 顶层配对 `malloc`/`free` `tmp` + 扑克牌 3 个 `while`（`i <= mid && j <= right`、`i <= mid`、`j <= right`）+ `[left, right]` 拷回；Hoare 快排 = 0 `malloc` + 值拷贝 `pivot` + 两个 `do-while` + `swap` + 再递归。
2. **存盘导出循环漏 `i++` 引发 ASan `heap-buffer-overflow`（`main` 第 331 行）**：
   - `RANK` 内已改成 `tmp_array[i++]`，但最后存盘导出仍写 `*(arr + i) = p->data;` 忘递增 `i`，致使 `arr[1..n-1]` 保持未初始化堆垃圾，`fprintf("%s")` 越界读崩。
   - **最小反例**：官方样例最终保存 3 条记录时在 `save_records_to_file` 触发 ASan 越界读。
3. **`strip_newline` 无符号 `size_t` 下溢与后缀减（连续两轮踩坑）**：
   - 先后出现 `s[tmp]` 指向 `'\0'`、`size_t tmp = strlen(s) - 1`（空串 `0 - 1` 回绕成 `SIZE_MAX`）、`tmp - 1 > 0` 与 `s[tmp--] = '\0'`（先清已为 `'\0'` 的位置，漏抹真正 `'\n'`）。
   - **最小反例**：`""` 在 `strlen(s) - 1` 下直接越界；`"CS101 Final Roster\n"` 在 `s[tmp--]` 下保留 `'\n'` 导致 `TITLE` 后多出空行。
   - **铁律固化**：`size_t len = strlen(s); while (len > 0 && (s[len - 1] == '\r' || s[len - 1] == '\n')) s[--len] = '\0';`。
4. **收尾清理与分支细节**：
   - 曾漏 `free_list` 入口 `head_ref == NULL` 判空与末尾 `*head_ref = NULL`、`insert_sorted` 两处 `malloc` 判空、`save_records_to_file` 的 `title` `fprintf` 检查 / 错误前 `fclose(fp)` / `if (n > 0)` 护 `NULL + 0`、`case 'D'` 的 `NOT FOUND`、`case 'R'` 空表 `break;` 以及 `SAVED %d\n` 换行与失败判断。
5. **非阻塞备忘**：
   - `main` 用 `switch (a[0])` 分发命令且未校验每条命令 `scanf` 返回值与 `main` 内部导出数组 `malloc` 判空（合法输入与 8 函数独立契约均无影响，明日全真模拟注意把命令解析写严）。

## 独立验收结果

- **严格编译**：`clang -std=c99 -Wall -Wextra -Werror -pedantic -Wvla`（ASan/UBSan 与 `-O2` 双跑）零警告、零报错。
- **8 函数独立拆分 + 内存/句柄追踪验收**（`.build/u4b/test_u4b.c`，ASan/UBSan 与 `-O2` 双跑全过）：
  - `strip_newline`：`NULL`、`""`、`"\n"`、`"\r"`、`"\r\n"`、`"\r\n\n\r"`、无换行、CRLF、多重尾换行全过，零下溢；
  - `insert_sorted` / `find_by_id` / `delete_by_id` / `free_list`：空指针防御、空表/插头/插中/插尾 OOM 注入（原表无损零泄漏）、重复 `id` 原地更新（0 次多余 `malloc`、原结点地址不变）、删头/删中/删尾存活地址校验、`*head_ref = NULL`，以及 **300 组随机操作序列（每组至多 60 步 + 5% OOM 注入）** 与独立参考模型 **0 差异**；
  - `sort_records`：`NULL`/`n<=1` 零 `malloc` 防御、OOM 无损安全返回、**`INT_MIN`/`INT_MAX` 溢出检验**、**300 组随机压力对拍**（全等/升序/逆序/高冲突对比 `qsort`）、**`n = 50000` 四模式压测**（`-O2`：升序 `4.7 ms` / 逆序 `3.4 ms` / 全等 `3.1 ms` / 随机 `6.2 ms`；ASan：`24.6～32.3 ms`），每次 `n > 1` 精确 1 次 `malloc` + 1 次 `free`；
  - `load_list_from_file` & `save_records_to_file`：空参/越界/缺文件不破坏原链表与原标题、空文件清旧表返 `0`、CRLF + 空行 + 残缺行 + 重复 `id` + 末行无换行、`n == 0 && arr == NULL` 零 UBSan、存盘读回闭环，**500 轮读写压测总计 `malloc_ok = 4758 / free = 4758 / live = 0`、`fopen = 1007 / fclose = 1007 / fclose_null = 0`**。
- **端到端 CLI 验收**（ASan 与 `-O2` 双跑，7 组全数 `diff -u` / `cmp -s` 逐字节一致）：
  1. 官方样例（`stdout` + 输出文件精确匹配）；
  2. 输出文件回读闭环（`m = 0`，`cmp -s` 零字节差异）；
  3. `/dev/null` 0 字节空文件（`LIST`/`RANK`/`DEL`/`INS`/`LIST`/`RANK`/存盘）；
  4. 全删空链表（`EMPTY`/`EMPTY`/`SAVED 0` 零 UBSan）；
  5. 缺失输入文件（`OPEN ERROR`）；
  6. 非法 `stdin`（单参数与 `m = -3` → `INVALID INPUT`，ASan 零泄漏）；
  7. 不可写输出路径（`SAVE ERROR`，ASan 零泄漏）。

## 复查计划

- 本次属提示 4 订正通过，已成功把单链表、归并排序与文件 I/O 串成一个 350 行级完整纯 C99 程序，但暴露出**归并 vs 快排串台**和 **`strip_newline` `size_t` 下溢/`--tmp`** 两个考前必须零提示一次写对的高危点。
- **明日（2026-12-21，12-22 考试前最后一天）**：进行 **限时零提示英文双题全真模拟**（覆盖指针/单链表/手写排序/文件读写综合 + Dev-C++ 兼容口径与提交物检查），只复写模拟中失手的模块，并过一遍考前防坑清单，早休息迎考 12-22。
