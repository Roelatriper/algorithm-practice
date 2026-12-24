# 纯 C 上机考前短期支线（2026-12-22 闭卷）

> 状态：已于 2026-12-23 圆满收官归档（正式考试提前 40+ 分钟交卷通过）。

本目录独立于 `problems/` 竞赛主线，用于 2026-12-22 校内纯 C 语言闭卷上机考试冲刺。

## 考试口径与编译红线

- **日期**：2026-12-22（闭卷，2 小时 / 120 分钟）
- **环境**：经典 Dev-C++（MinGW GCC），明确允许 **C99**（宽容 C11）
- **本地编译标准**：全程使用严格 ISO C99：
  ```sh
  clang -std=c99 -Wall -Wextra -fsanitize=address,undefined your_code.c -o .build/out
  ```
  不使用 C++ 语法（无 STL、`&` 引用、`new`/`delete`），不使用非标准 POSIX 扩展（如 `getline`、`strdup`）。
- **核心强化项**：纯 C **指针操作**（结构体指针传参/交换、指针算术遍历、返回结点指针与 `NULL`、`Node **` 或返回新头指针、动态内存 `malloc`/`free`）、单链表增删查释放、手写归并排序与快速排序、**文件读写与综合记录程序（学生 12-16 确认必考且为重点）**。
- **提交与安全边界**：真实个人信息、校内原文档、Word 文件及 `.exe`/编译产物**不得入库**（编译输出统一放 `.build/`）。

## 目录清单

- `01-diagnostic-array-and-list/`：首练诊断英文双题（结构体数组两级选择排序+去重返回值分步验收；单链表建表+按编号查找+释放）
  - `task1-array/statement.md`
  - `task2-list/statement.md`
- `02-linked-list-insert-delete/`：单链表有序插入、按编号删除与释放（对比返回新头指针 vs 二级指针 `Node **` 改表头、空表/删头/删中/删尾/重复 ID 原地更新）
  - `statement.md`
- `03-merge-and-quick-sort/`：纯 C 手写排序（禁用 `qsort`）
  - `merge-sort/statement.md`（手写稳定归并排序：单次 `malloc` 临时缓冲区、闭区间 `[left, right]` 分治、剩余段收尾与回写边界）
  - `quick-sort/statement.md`（手写原地快速排序：`const Player *` 双关键字比较器、`Player *` 结构体交换、Hoare 双指针分区与区间严格缩小、有序/逆序/全相等防退化）
- `04-file-io-and-integrated/`：纯 C 文件读写与综合记录程序
  - `file-io/statement.md`（纯 C 文件 I/O 专项：`fopen`/`fclose` 判空、`int` 接 `fgetc` 判 `EOF`、`fgets` 读含空格整行与剥 `\r\n`、`sscanf` 返回值过滤、空文件与末行无换行处理、结构体存盘与读回）
  - `integrated/statement.md`（纯 C 综合记录程序串联：文件加载建有序单链表 + 插删查释 + 导出数组手写 $O(n \log n)$ 排序 + 排行榜与回写保存，顺带闭卷合验单链表、排序与文件 I/O）
- `05-timed-mock-exam/`：考前限时零提示英文双题全真模拟（同背景双题 + Dev-C++ 兼容口径 + 可选提交物打包自查）
  - `README.md`（模拟考规则、计时要求与虚构身份提交物自查清单）
  - `task1-array-sort-dedup/statement.md`（Task 1：结构体数组动态分配、手写原地快速排序与按区保留最高温去重返回值）
  - `task2-file-and-list/statement.md`（Task 2：文件字符/行数统计、文件加载与有序单链表增删查释及回写保存）
  - `review.md`（模拟复盘与 12-22 考前 10 条保命清单）
