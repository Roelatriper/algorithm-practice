# 复盘：纯 C 第 3 单元（A）——手写稳定归并排序（Merge Sort）

- 日期：2026-12-16
- 最终通过稿：`attempts/edited-2026-12-16-1449.c`（首稿 `attempts/attempt-2026-12-16-1449.c` 完整保留，原稿曾在移目录误改后由教师按首读快照一字不差恢复为 2212 字节）
- 用时：首稿约 **40 分钟**（14:49～15:29）；订正与自测约 **30 分钟**（15:31～16:01，含一次“内部函数 vs 对外接口防御判空”工程讨论）
- 最高提示等级：**4**（写前 3 问 2 级纠偏 `<=` 稳定性、`j = mid + 1` 与 `k = left` 及两段收尾 `while` 的扑克牌合并模型；首稿 4 级定位 `merge_sort_range` 误调 `merge_ranges`、回写方向/位置/闭区间错误、漏 `free(tmp)` 与 `sizeof(Order[n])` VLA 写法；订正途中 4 级纠偏 `free(tmp)` 放进递归层与多余 `for` 循环）

## 已经做对

- 开场独立答出局部 `Order arr[100000]` 会在 **stack** 上爆栈、`tmp` 拷回 `arr` 只写 `[left, right]`（`2..7`）范围，`stack` vs `heap` 概念已稳固。
- 首稿即一次写对 `merge_ranges` 的完整双指针核心（`i = left, j = mid + 1, k = left`、稳定 `<=` 判断、两段收尾 `while`），并保住全部 4 个函数原型与 `main` 的 `%31s` 和 `free(a); a = NULL;`。
- 主动提出“外层已校验，内部再重复判空是否冗余”的工程思考，理清“对外契约入口判空 vs 纯内部私有函数不重复判空”的边界。
- 订正版把 `merge_sort_range` 精简为纯 5 行标准分治递归，`merge_sort_orders` 做到同层配对 `malloc`/`free` 且无 VLA；自主设计 4 组测试覆盖 `n = 0`、`n = 1`、全相等 `price`（稳定保序）与含重复/负值价格的混合序列，手算预期与运行结果全部准确。

## 暴露的关键错误与最小反例

1. **分治递归误解（首稿 & 订正初版 `merge_sort_range`）**：
   - 首稿前两步调用了 `merge_ranges` 而不是递归调用 `merge_sort_range` 自身；订正中途又试图用两个 `for` 循环按 `.id` 手动切段。
   - **最小反例**：官方 7 元素样例在首稿下输出与原输入完全一致，未发生递归拆分与排序。
2. **回写方向、位置与闭区间边界全错（首稿）**：
   - 写在 `merge_sort_range` 内且写成 `for (int i = 0; i < right; i++) tmp[i] = arr[i];`——方向写反导致 `arr` 从未更新，从 `0` 开始且 `< right` 会污染 `[0..left-1]` 并漏掉 `right`。
   - **最小反例**：任意 `n >= 2` 未排序输入或独立调用 `merge_ranges(arr, tmp, 2, 4, 7)`。
3. **内存归属与 VLA 细节**：
   - 首稿 `merge_sort_orders` 申请 `tmp` 后漏 `free(tmp)`；订正中途把 `free(tmp)` 错放进递归函数 `merge_sort_range`（触发 Use-After-Free / Double-Free）；首稿两处 `malloc(sizeof(Order[n]))` 使用了 C99 VLA 类型（且 `n = 0` 非法）。
   - **铁律沉淀**：**谁 `malloc`，谁 `free`（同一层配对）**；标准 C99 动态数组分配写 `malloc((size_t)n * sizeof(Order))`。
4. **未阻塞的细节备忘**：
   - `merge_ranges` 与 `print_orders` 省略了直接传入 `NULL` 指针时的入口防御（`statement.md` 契约要求对外直接调用 `NULL` 时安全返回），`print_orders` 使用下标 `arr[i]` 而非 `const Order *` 指针步进；自主 4 组测试未单独列出非全等的严格降序用例（已由教师补测通过）。

## 独立验收结果

- 编译：`clang -std=c99 -Wall -Wextra -Werror -pedantic -Wvla`（ASan/UBSan 与 `-O2` 普通编译双跑）零警告、零报错。
- 端到端测试：官方样例、学生 4 组自测（`n = 0`、`n = 1`、全等 `price = 3`、混合重复与负值 `-20`）及教师严格逆序测试全部精确通过。
- **独立拆分、稳定性与内存追踪验收**（`.build/u3/test_u3_merge.c`，ASan/UBSan 与 `-O2` 普通双跑）：
  - 独立调用 `merge_ranges(arr, tmp, 2, 4, 7)` 与 `merge_sort_range(arr, tmp, 3, 8)`：子区间稳定归并/排序精确无误，区间外哨兵元素完全未被修改，**0 次 `malloc`/`free`**；
  - `merge_sort_orders(NULL, 5)`、`n = 0`、`n = 1` 均安全返回且 **0 次分配**；OOM 注入（`malloc` 返回 `NULL`）安全返回、原数组无损、零泄漏；
  - **300 组随机压力对拍**（高冲突窄值域 / 全等 / 已升序 / 严格逆序 / 混合正负，对比独立稳定插入排序）：每次 `n > 1` 精确 **1 次 `malloc` + 1 次 `free`**，零泄漏、零重复释放、**100% 稳定一致**；
  - **`n = 50000` 性能压测**：ASan 下 **41.7 ms**、`-O2` 普通编译 **17.6 ms**，排序与稳定性 100% 正确（精确 1 次分配/释放）。

## 复查计划

- 本次属提示 4 订正通过，不记独立过关。
- **24 小时闭卷重写**：最早 **2026-12-17 16:02**（重点验收零提示 5 行标准 `merge_sort_range`、同层配对 `malloc`/`free`、稳定 `<=` 与 `[left, right]` 回写，以及 `const Order *` 指针遍历和公开接口判空）。
- **下一项纯 C 内容**：**第 3 单元（B）——手写快速排序（Quick Sort，禁用 `qsort`）**，并穿插已解锁的 Task 1 / Task 2 / 第 2 单元（今晚 `21:53` 解锁）隔日闭卷重写。
