# 复盘：纯 C 第 2 单元（单链表有序插入、按编号删除与二级指针释放）

- 日期：2026-12-15
- 最终通过稿：`attempts/edited-2026-12-15-1529-v2.c`（首稿 `attempts/attempt-2026-12-15-1529.c` 与一轮订正 `attempts/edited-2026-12-15-1529.c` 均完整保留）
- 用时：首稿约 **68 分钟**（15:29～16:37，含一次 `const BookNode *` 语法问答，因去上课中止调试）；两轮订正与自测约 **15 分钟**（21:35～21:52）
- 最高提示等级：**4**（开场独立想到 `**` 二级指针方案，补讲返回新头指针方案；写前 3 问 2 级纠偏 `*head_ref = tmp`、单结点删头无需特判、`prev+curr` 与 `head == NULL || id < head->id`；编码中 1 级解释 `const BookNode *p` “左定值右定向”；首稿 4 级定位 `insert_sorted`、`delete_by_id` 与 `free_list` 错点，一轮订正 4 级定位 `head == NULL` 分支漏 `head->next = NULL` 与 `malloc` 判空）

## 已经做对

- 主动想到二级指针 `Node **` 改表头；首稿即保住全部 4 个函数原型并通过严苛 C99 `-Wall -Wextra -Werror` 编译。
- `print_list`、`main` 命令分发（同时正确使用 `head = insert_sorted(...)` 与 `delete_by_id(&head, ...)` / `free_list(&head)` 两类调用）与 `delete_by_id` 删头/删中/删尾核心接线均一次写对。
- 二轮订正听完提示后独立删去多余的 `if (head == NULL)` 特判，让空表与插表头统一复用 `else if (prev == NULL)`（`tmp->next = head;` 自然置 `NULL`），同时补齐两处 `malloc` 失败判空，代码极简整洁。
- 3 组自测覆盖 `m = 0` 空命令、空表删除+插入、逆序连续插头与表头重复 `id` 原地更新，预期输出全部准确。

## 暴露的关键错误与最小反例

1. **`insert_sorted` 首稿逻辑套进 `while (p != NULL)`**：
   - 空表首次 `INS` 直接跳过循环并 `return 0`（`NULL`），导致链表永远保持 `EMPTY`；循环内还混入 `flag == NULL` 解引用 `flag->id`、首轮即 `return` 与尾插误判表头。
   - **最小反例**：`2 / INS 20 Algorithms 450 / PRT` 误输出 `EMPTY`。
2. **一轮订正 `if (head == NULL)` 漏设 `head->next = NULL` + 编译旧文件**：
   - 单独拆出的空表分支忘了初始化 `head->next = NULL`，`malloc` 未清零内存触发 ASan/UBSan `0xbebebebebebebebe` 崩溃；且终端重复运行旧文件名 `attempt` 导致误以为修改未生效。
   - **最小反例**：连续两次 `INS`（如 `INS 20 ...` 后 `INS 10 ...`）在 ASan 下直接 `SEGV`。
3. **二级指针判空顺序与置空契约**：
   - 首稿 `delete_by_id` 与 `free_list` 先解引用 `*head_ref` 后判 `head_ref == NULL`，且 `free_list` 漏了末尾 `*head_ref = NULL;`。
   - **最小反例**：直接调用 `delete_by_id(NULL, 10)` 或 `free_list(NULL)` 崩溃；调用 `free_list(&head)` 后 `head` 成为悬空指针。

## 独立验收结果

- 编译：`clang -std=c99 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined` 与普通 `-std=c99 -Wall -Wextra -Werror -pedantic`（模拟 Dev-C++）均零警告、零报错。
- 端到端测试：官方样例（ASan 与普通编译双测）、学生 3 组自测、教师补测“单结点删除 → `EMPTY` → 再次删除 → 重插”全部精准通过。
- **独立拆分与内存/指针追踪验收**（`.build/u2/test_u2_harness.c`，ASan 与普通编译双跑）：
  - 定向边界全过：`delete_by_id(NULL, ...)` / `free_list(NULL)` 安全；空表与非空表 `malloc` 返回 `NULL` 模拟（OOM）均保持原表完整且零泄漏；重复 `id`（头/中/尾）原地更新 **0 次多余 `malloc`** 且原结点地址不变；删中/删头/删尾后其余存活结点地址精确不变；`free_list(&head)` 后精确置 `head == NULL`；
  - **300 组随机操作序列对拍**（每组 1～60 步 `INS`/`DEL` 混合，窄 ID 范围高频冲突 + 5% OOM 注入）：顺序、字段、存活结点地址、精确分配/释放次数、零泄漏、零重复释放、零非法释放全部 **0 差异**。

## 复查计划

- 本次属提示 4 订正通过，不记独立过关。
- **24 小时闭卷重写**：最早 **2026-12-16 21:53**（重点验收零提示写出统一版 `insert_sorted`、`BookNode **` 判空顺序、`delete_by_id` 与 `free_list` 置空，以及改后核对文件名并重编的习惯）。
- **下一次纯 C 新课**：**纯 C 第 3 单元——手写归并排序 → 快速排序**（禁用 `qsort`，先从归并排序开始，穿插已解锁的 Task 1 / Task 2 闭卷重写）。
