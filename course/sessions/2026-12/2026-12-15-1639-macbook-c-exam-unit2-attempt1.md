# 课程记录：纯 C 第 2 单元——单链表有序插入、删除与释放（开课与首稿诊断）

- 日期时间：2026-12-15 10:23 ～ 16:39（10:30 ～ 15:24 休息中断；15:29 ～ 16:37 独立编码与初调）
- 设备：MacBook
- 当前阶段：考试繁忙周（12-13 ～ 12-22 冲刺纯 C99 闭卷上机）· 纯 C 支线第 2 单元进行中
- 本次目标：启动纯 C 第 2 单元 `c-exam/02-linked-list-insert-delete/`（对比返回新头指针 `BookNode *` 与二级指针 `BookNode **` 改表头），完成写前 3 问与首稿独立实现并定位问题

## 学生作答与证据

- 独立用时：首稿 `c-exam/02-linked-list-insert-delete/attempts/attempt-2026-12-15-1529.c` 约 **68 分钟**（15:29～16:37，含一次 `const BookNode *` 编译报错问答与初步调试；16:39 因去上课中止调试并交稿，尚未完成订正与自测）
- 最高提示等级：**4**（开场前置独立答出 `EquipNode **head` 二级指针方案，教师补讲返回新头指针方案；写前 3 问 2 级纠偏 `*head_ref = tmp` 与单结点删头无需特判、`prev + curr` 前驱定位，及 `head == NULL || id < head->id` 插头条件；编码中 1 级解释 `const BookNode *p` “左定值右定向”；课尾 4 级定位 `insert_sorted`、`delete_by_id` 与 `free_list` 错误区域，保留代码修改给学生课后独立另存订正版）
- 完成情况：
  - 开场前置：直接答出二级指针 `EquipNode **head`，补齐“返回新头指针”对比与选用时机。
  - 写前 3 问：准确记住删头前先存 `next` 再 `free`，并正确理解重复 `id` 原地更新；纠偏 `head_ref = &head_ref->next` 改错层级且 `free` 后再解引用、误以为单结点删头需特判，以及单链表删非头结点需要前驱 `prev` 的原因；随后独立答对删尾结点后 `prev->next` 自动变为 `NULL` 且无需特判。
  - 首稿编码：经 1 处 `const BookNode *p = head;` 语法说明后，通过 `clang -std=c99 -Wall -Wextra -Werror -fsanitize=address,undefined` 零警告编译；但运行官方样例全部 `INS` 未生效，输出全为 `NOT FOUND` / `EMPTY`。
  - 教师编译运行与静态诊断：确认 `print_list` 与 `main` 命令分发及传参（`head = insert_sorted(...)`、`delete_by_id(&head, ...)`、`free_list(&head)`）全对；`delete_by_id` 删头/删中/删尾核心接线正确，仅第 58 行先解引用 `*head_ref` 早于第 59 行判空；`insert_sorted` 存在 4 处缺陷导致空表直接 `return 0`（`NULL`）；`free_list` 漏 `if (head_ref == NULL) return;` 且未把 `*head_ref` 置为 `NULL`。
- 相关文件：
  - `c-exam/02-linked-list-insert-delete/statement.md`（新建英文题面，4 函数原型覆齐两种改表头风格）
  - `c-exam/README.md`（补充第 2 单元目录项）
  - `c-exam/02-linked-list-insert-delete/attempts/attempt-2026-12-15-1529.c`（首稿，原样保留）

## 诊断

- 已经做对：
  - 独立想到二级指针 `**` 改表头；首稿完整保住 4 个函数原型并通过严苛 C99 编译；
  - `print_list`、`main` 命令循环（含 `%3s`/`%31s` 与两种改表头调用方式）完全正确；
  - `delete_by_id` 删头（`prev == NULL` 走 `tmp = (*head_ref)->next; free(*head_ref); *head_ref = tmp;`）与删非头（`prev->next = p->next; free(p);`）核心逻辑一次写对。
- 第一处关键错误：`insert_sorted` 用 `while (p != NULL)` 包住了整个建结点与插入逻辑，且循环后直接 `return 0`（即 `NULL`），导致空表首次 `INS` 完全跳过循环、链表永远为空；此外循环内还存在 `flag == NULL` 时访问 `flag->id` 空指针解引用、首轮即 `return` 无法继续向后查找，以及尾插时 `flag_prev == NULL` 误走插头分支。次要问题：`delete_by_id` 第 58 行与 `free_list` 第 93 行先解引用 `*head_ref` 后判空，`free_list` 末尾漏写 `*head_ref = NULL;`。
- 错误类别：实现 / 边界
- 最小反例：任意首次空表插入 `1 / INS 20 Algorithms 450` 后 `PRT` 输出 `EMPTY`（而非 `20 Algorithms 450`）；直接调用 `delete_by_id(NULL, 10)` 或 `free_list(NULL)` 在解引用 `*head_ref` 处崩溃；调用 `free_list(&head)` 后 `head` 仍指向已释放内存（悬空指针）。

## 掌握变化

- 新掌握：无（第 2 单元首稿未通过，待课后订正与独立拆分验收）
- 仍在学习：纯 C99 单链表有序插入循环不变量、`BookNode **` 判空顺序与 `*head_ref = NULL` 契约、`const` 指针修饰语义（左定值右定向）
- 需要延迟复习：
  - **已解锁**：纯 C Task 1 24 小时闭卷重写（`12-14 20:35`）；竞赛 `037` 24 小时闭卷重写（`12-13 19:46`）；CCPC L 7 天延迟重写（`12-03 18:52`）
  - **今晚解锁**：纯 C Task 2 24 小时闭卷重写（`2026-12-15 17:18`）

## 下一步

1. **课后紧接订正纯 C 第 2 单元**：保留首稿不动，另存 `c-exam/02-linked-list-insert-delete/attempts/edited-2026-12-15-1529.c`（或当次时间戳），按 4 级定位独立修复 `insert_sorted`（建议先用 `while (p != NULL && p->id < id)` 推进 `prev`/`p`，跳出后统一处理“重复更新 / `prev == NULL` 插头 / `prev->next` 插中尾”三种情况）、`delete_by_id` 判空顺序与 `free_list` 判空及 `*head_ref = NULL;`，编译跑通官方样例与自造边界测试后由教师做独立拆分 + 内存零泄漏/随机对拍验收。
2. **第 2 单元验收后推进考前主线**：穿插 Task 1（已解锁）/ Task 2（今晚 `17:18` 解锁）隔日闭卷重写，随后进入 **纯 C 手写归并排序 → 快速排序**、**文件 I/O 与综合程序**，以及 **12-20 限时零提示英文双题模拟**；竞赛主线余力穿插已解锁的 `037` 闭卷重写。
