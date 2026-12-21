# 复盘：纯 C 第 5 单元——考前限时零提示英文双题全真模拟与考前保命清单

- 日期：2026-12-21（距 2026-12-22 闭卷上机前 1 天）
- 正式考试时长确认：**2 小时（120 分钟）**；学生自设限时 **1 小时 50 分钟**（主动预留 10 分钟给机房提交与截图打包，实际从 `15:49` 写至 `17:50`）
- 限时零提示原稿（均完整保留）：
  - Task 1：`task1-array-sort-dedup/attempts/attempt-2026-12-21-1611.c`（`15:49 ～ 17:25`，约 **96 分钟**，仅测官方样例）
  - Task 2：`task2-file-and-list/attempt-2026-12-21-1725.c`（`17:25 ～ 17:50`，约 **25 分钟**，未写完，保留原路径不动）
- 赛后定向短修：
  - Task 1 订正稿：`task1-array-sort-dedup/attempts/edited-2026-12-21-1611.c`（经 2 级“体育老师分队”物理模型打通后，约 **53 分钟** 写出 Hoare 快排框架 + 4 级定位 3 处后 **6 分钟** 修通，核心 5 函数全过；学生因考前疲劳主动跳过最后 2 处 `main` 微调及 Task 2 赛后补写）
- 最高提示等级：限时模拟阶段 **0**（未在限时内双题全过）；Task 1 赛后定向订正 **4**（2 级物理模型打通 Hoare 快排 + 4 级定位第 51 行 `< 0`、去重逻辑与 `main` 检查顺序）

## 限时零提示阶段表现与诊断

### 已经稳住的 0 提示能力
- **归并排序 3 `while` 核心**（Task 1 原稿 `L40-L62`）：`left + (right - left) / 2`、两路递归、3 个 `while`、`[left, right]` 回写、顶层配对 `malloc`/`free` 全部 0 提示一次写对，彻底摆脱昨日与快排串台的问题，严格 ISO C99 零警告过编。
- **`strip_newline`**（Task 2 原稿 `L16-L24`）：昨日连续踩坑的 `size_t` 无符号下溢与 `--t` 今日 0 提示一次全对。
- **`find_by_id` 与 `print_stations`**：均 0 提示一次全对（`find_by_id` 主动利用有序性提前返回 `NULL`）。
- **考场时间与取舍意识**：主动预留 10 分钟给提交机；卡在快排时没有无限死磕而是果断切归并保分（明天只需把止损阈值收紧到 5 分钟内并避免第一题超时挤占第二题）。

### 暴露的 6 处考场高危雷与最小反例
1. **Task 1 耗时失控（96 分钟挤爆 Task 2）**：卡快排 + 把有序数组 5 行原地去重绕路写成 35 行链表（且 `0` 次 `free` 导致 100% 内存泄漏、最坏 $O(n^2)$）。
2. **Task 1 `cmp_station` 比较器符号整体写反**（原稿 `L23-L37`）：`a` 排在 `b` 前面反倒返回正数，靠归并里 `>= 0` 负负得正蒙过样例；独立单测 `cmp_station` 直接全错。
3. **Task 1 原型与输出细节**：原稿注释了 `swap_station`，`"SORTED: "` 多尾随空格、`"INVALID INPUT."` 多句号、`n == 0` 直接 `malloc(0)`。
4. **Task 2 `count_file_stats` 运算符优先级四连雷**（原稿 `L30-L35`）：
   - `while (tmp = fgetc(fp) != EOF)` → `!=` 优先于 `=`，`tmp` 恒为 `1`；
   - `*out_chars++;` / `*out_lines++;` → `++` 优先于 `*`，移动了指针本身；
   - 漏清零 `*out_chars = 0;` 与 `prev_tmp = 0;`；
   - 末行判 `prev_tmp == '\n'` 写反（应为 `*out_chars > 0 && prev_tmp != '\n'`）。
5. **Task 2 `insert_sorted` 拆 3 处 `malloc` 致空指针崩溃**（原稿 `L39-L65`）：循环漏 `prev = p;`；插表头 `prev->next` 空指针解引用且漏 `return`；尾部 `p->next` 时 `p` 已是 `NULL`；3 处 `malloc` 均未判空。
6. **Task 2 Dev-C++ C99 硬编译报错**（原稿 `L115`）：`case 'I': Station tmp;` 在标准 C99 下禁止标签后直接声明变量（Clang 报 `-Wc23-extensions`，Dev-C++ `-std=c99` 直接报错），必须加 `{ ... }` 花括号或提到 `switch` 外；`HEADER`/`LOADED` 漏 `\n`。

## 赛后验收结果与如实保留缺口

- **Task 1 订正版**（`task1-array-sort-dedup/attempts/edited-2026-12-21-1611.c`）：
  - 严格编译：`clang -std=c99 -Wall -Wextra -Werror -pedantic -Wvla`（ASan/UBSan 与 `-O2` 双跑）零警告。
  - **独立拆分 + 压力对拍全过**：`swap_station`、`cmp_station`（含 `INT_MIN`/`INT_MAX` 防溢出与正确符号）、独立预排序 `deduplicate_keep_max_temp`（`(arr+i)->zone` 指针步进、0 `malloc`）、`print_stations`、`quick_sort_stations`（Hoare 原地快排，**0 次 `malloc`**）全部通过；300 组随机 vs `qsort` 0 差异；`n = 50000` 四模式 `-O2` 用时：**有序 `10.95 ms`、逆序 `9.26 ms`、全相等 `7.92 ms`、随机 `12.61 ms`**（ASan `18.59～33.91 ms`）。
  - **未改小尾巴（学生因疲劳跳过，如实记缺口）**：`main` 第 108 行 `PEAK_COUNT:%d\n` 少 1 个空格；第 95 行 `malloc(0)` 未加 `if (n > 0)` 护卫；第 11～14 行残留未用 `struct node`。
- **Task 2**：限时未完稿，学生考前主动跳过赛后补写；保留未通过状态，不计过关。

---

## 2026-12-22 纯 C 闭卷上机 10 条保命清单（考前 2 分钟速览）

1. **2 小时时间红线**：Task 1 死卡 **≤ 40 分钟**（卡住某步 5 分钟立刻止损换稳妥做法），Task 2 留 **60 分钟**，最后留 **15～20 分钟**复测、检查文件名与在提交机打包截图。
2. **先看函数原型和英文正文，别只看样例**：参数类型、返回值、`const` 一个字都不能改；比较器铁律——**`a` 排在 `b` 前面返回负数（`< 0`），相等返回 `0`，否则返回正数（`> 0`）**，数字比较永远用 `<` / `>` 绝不用减法。
3. **归并 vs Hoare 快排一句话分家**：
   - **归并（扑克牌）** = `left >= right` 停 → 先递归 `[left, mid]` 与 `[mid+1, right]` → 3 个 `while` 合进 `tmp` → 拷回 `[left, right]`；顶层谁 `malloc` 谁 `free`；
   - **快排（体育老师分队）** = 值拷贝 `T pivot = arr[mid]` → `i = left - 1, j = right + 1` → `while (i < j)` 里 `do { i++; } while (cmp < 0);`、`do { j--; } while (cmp > 0);`、`if (i < j) swap` → 再递归 `[left, j]` 与 `[j+1, right]`（0 `malloc`）。
   - 两个中点一律写 `left + (right - left) / 2`。
4. **有序数组去重永远只要 5 行原地写回**：`for (int i = 0; i < n; i++)` 若 `i == n - 1 || strcmp(...) != 0` 就写进 `arr[out++]`——别绕路建链表，既快又 0 泄漏。
5. **单链表有序插入只用 1 处 `malloc` 统一模板**：先 `while (curr != NULL && curr->id < x.id) { prev = curr; curr = curr->next; }` → 若 `curr && curr->id == x.id` 原地更新直接返回 → 唯一 1 次 `malloc`（判 `NULL`）→ `node->next = curr` → `if (prev == NULL) return node; prev->next = node; return head;`。
6. **二级指针 `Node **` 与释放铁律**：`delete_by_id` / `free_list` 一律**先判 `head_ref == NULL` 再碰 `*head_ref`**；`free_list` 循环先存 `next = curr->next` 再 `free(curr)`，结尾置 `*head_ref = NULL;`。
7. **文件 I/O 括号优先级四件套**：
   - `int ch; while ((ch = fgetc(fp)) != EOF)`（`int` 接返回值，赋值必须加括号！）；
   - 通过指针改数值必须加括号 **`(*out_chars)++;`**，绝不写 `*out_chars++`；
   - 末行无换行计数：`if (*out_chars > 0 && last != '\n') (*out_lines)++;`；
   - 读行用 `while (fgets(line, (int)sizeof(line), fp) != NULL)` + `sscanf(...) == k`，禁用 `while (!feof(fp))`；`fopen` 失败（`NULL`）前不破坏原表且绝不调用 `fclose(NULL)`。
8. **`strip_newline` 固定 4 行模板**：`if (s == NULL) return; size_t len = strlen(s); while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) s[--len] = '\0';`。
9. **Dev-C++ C99 必防语法与内存坑**：
   - `switch` 的 `case` 里要声明变量必须加 `{ ... }` 花括号（或直接用 `if / else if (strcmp(...) == 0)`）；
   - 不用 VLA、不用 `getline`/`strdup`/`gets`；动态数组只写 `malloc((size_t)n * sizeof(T))` 且 `n == 0` 跳过 `malloc` 保持 `NULL`；
   - 每次改动代码后，**确认编译和运行的是最新保存的文件**。
10. **交卷前 2 分钟必验 4 组边界**：空数据（`n = 0` / 空文件）、单元素（`n = 1` / 删光剩 `EMPTY`）、首尾与重复/全相等、文件打不开/格式提示字符（逐字核对空格、冒号、换行和没有多余句号）。
