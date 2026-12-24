# 复盘：纯 C 首练诊断 Task 2（单链表尾插建表、原结点指针查找与释放）

- 日期：2026-12-14
- 最终通过稿：`attempts/edited-2026-12-14-1606-v2.c`（首稿 `attempts/attempt-2026-12-14-1606.c` 与一轮订正 `attempts/edited-2026-12-14-1606.c` 均保留在 `attempts/`；注：学生 16:48 复制编辑前误触首稿第 15 行，16:29 原始首稿第 15～16 行为 `EquipNode *head=malloc(sizeof(EquipNode)),*tail=head; head->next=NULL;`）
- 用时：首稿约 **26 分钟**（16:06～16:29）；两轮订正与自测约 **40 分钟**（16:34～17:17）
- 最高提示等级：**4**（写前 3 问 1 级纠偏 `n=1` 漏 `NULL`、`.`/`->` 语法及 `free_list` 释放顺序反例；首稿 4 级定位多建幽灵尾结点、`free_list(NULL)` 空指针崩溃与 `main` 漏调 `free_list`；一轮订正 4 级定位函数粘贴错位及 `tail==NULL` 解引用崩溃）

## 已经做对

- 首稿 26 分钟独立达到 `clang -std=c99 -Wall -Wextra -Werror` 零警告并通过官方样例，`%31s` 去 `&`、`->` 运算符与 3 个函数原型一次写准。
- `find_by_id` 首稿即完全符合契约：精准返回原结点指针、不在函数内打印、未命中返回 `NULL`。
- 概念迁移扎实：独立答对 `free_list` 内部 `head = NULL` 不影响 `main` 中的 `head`（复用 Task 1 指针值拷贝教训），并在 `main` 主动补上 `free_list(head); head = NULL;`。
- 独立写出完全正确的 `while` 循环版 `free_list` 三步释放顺序（`next = p->next; free(p); p = next;`）。

## 暴露的关键错误与最小反例

1. **`create_list` 永远多建 1 个未初始化“幽灵尾结点”**：
   - 首稿循环前先 `malloc` 1 个结点，循环内每读 1 条再 `malloc` 1 个新结点，导致 `n` 条数据申请了 `n + 1` 个结点、`create_list(0)` 未返回 `NULL`。
   - **最小反例**：普通编译（无 ASan，模拟 Dev-C++）输入 `0 / 1 / 0`，程序读到未初始化幽灵结点误输出 `FOUND: 0  0`。
2. **`free_list(NULL)` 空指针解引用 & `main` 漏释放**：
   - 首稿递归版第 1 行直接访问 `head->next`，对 `NULL` 崩；且 `main` 末尾忘记调用 `free_list(head)`（macOS ASan 默认不检泄漏导致未被自测拦下）。
3. **改后未重编与 `malloc` 失败写法**：
   - 一轮订正未编译运行即提交，把迭代释放循环误贴进 `find_by_id`、且 `head=NULL` 后循环内直接 `&tail->id` 解引用 `NULL`；
   - 终版 `if (node == NULL) goto flag;` 在真实 OOM 时会死循环，考场应改用 `free_list(head); return NULL;`（或 `exit(1)`）。

## 独立验收结果

- 编译：`clang -std=c99 -Wall -Wextra -Werror -fsanitize=address,undefined` 与普通 `-std=c99 -Wall -Wextra -Werror` 均零警告、零报错。
- 端到端测试：官方样例、学生自测 3 组（`n=0`、`n=5` 首/尾/未命中、`n=1` 命中）、教师补测 `n=0` 查 `0/104`（普通编译与 ASan 双测）、`n=1` 命中/未命中/查 `0`、`n=0, q=0` 全部通过。
- **独立拆分与内存追踪验收**（`.build/test_task2_harness.c`，303 组含 `n=0`、`n=1`、官方样例与 300 组 `n ∈ [0, 100]` 随机数据）：
  - 精确校验 `create_list(n)` 申请次数 `== n`、链表长度 `== n`、顺序一致、尾结点 `next == NULL`、`create_list(0) == NULL`；
  - 精确校验 `find_by_id` 命中时返回**原结点地址**（`res == nodes[i]`），未命中与空表返回 `NULL`；
  - 精确校验 `free_list(NULL)` 安全且 `free_list(head)` 后**零内存泄漏、零重复释放**。

## 复查计划

- 本次属提示 4 订正通过，不记独立过关。
- **24 小时闭卷重写**：最早 **2026-12-15 17:18**（重点验收零提示写出正确 `create_list`、迭代 `free_list`、规范 `malloc` 判空，以及先编译运行再交卷的习惯）。
- **首练双题收口后的 12-15 ～ 12-21 考前校准路线**：
  1. 单链表增删释放（重点攻克 `Node **` / 返回新头指针、删头/插头/删尾/删不存在结点）+ Task 1/Task 2 隔日闭卷重写；
  2. 纯 C 手写归并排序 → 快速排序（禁用 `qsort`，覆齐重复/全相等/逆序边界）；
  3. 文件 I/O（`fopen`/`fscanf`/`fgets`/`fprintf`、空文件、末行无换行、`int` 接 `getchar()` 判 EOF）与综合记录程序；
  4. **12-20** 限时零提示英文双题模拟（含 Word 源码+截图提交物虚构演练）。
