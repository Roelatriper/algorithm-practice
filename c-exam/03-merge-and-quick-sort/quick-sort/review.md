# 复盘：纯 C 第 3 单元（B）——手写原地快速排序（Quick Sort）

- 日期：2026-12-17
- 最终通过稿：`attempts/edited-2026-12-17-1644.c`（首稿 `attempts/attempt-2026-12-17-1644.c` 2234 字节完整保留）
- 用时：首稿约 **42 分钟**；订正与自测约 **10 分钟**
- 最高提示等级：**4**（写前 3 问独立答对第 2 问，教师 2 级补齐 `left <= j < right` 严格缩小证明、2 元素反例、稳定性与全相等均分原理及 Hoare 双指针模型；首稿 4 级定位 `partition_range`/`quick_sort_range` 职责倒置、缺外层 `while (i < j)` 与 `if (i < j)` 保护、`arr + p` 传地址当枢轴踩中房间陷阱、单分支递归 `[i, j]` 及 3 处边界防御；订正中提醒终端误编旧原稿与 `print_players` 补判空）

## 已经做对

- 写前诊断第 2 问一次精准答出核心指针与溢出坑：“pivot 指向原房间但房间里数据已换走”与“减法比较可能溢出”。
- 主动追问“为什么递归区间必须严格缩小、为什么选向下取整 `mid` + 返回 `j` 能数学保证 `left <= j < right`”并彻底弄懂原理，不死背模板。
- 首稿即一次性零警告通过严格 C99（`-Wall -Wextra -Werror -pedantic -Wvla -fsanitize=address,undefined`），全部 6 个原型精准符合，排序内 **0 次 `malloc`**；`cmp_player`（`score` 降序、`id` 升序、平局返回 `0`、防 `INT_MIN/INT_MAX` 溢出）与 `quick_sort_players` 首稿一次写全对。
- 补齐昨天归并留下的指针遍历小尾巴：首稿即主动使用 `arr + i` 与 `const Player *p` 指针步进；订正稿 10 分钟内直接写出干净标准的 Hoare `partition_range`、5 行 `quick_sort_range` 与完整公开入口判空。
- 自主 5 组测试设计覆盖极全（`n = 0`、`n = 1`、`n = 50000` 全相等、逆序含负分、同分不同 `id` 含负分），手算预期 100% 准确。

## 暴露的关键错误与最小反例

1. **函数职责倒置与 Hoare 循环缺失（首稿第 23～41 行）**：
   - `partition_range` 仅返回 `left + (right - left) / 2`；双指针扫描写进 `quick_sort_range`，且缺少外层 `while (i < j)` 与交换前 `if (i < j)` 判断，末尾只单分支递归 `quick_sort_range(arr, i, j)` 丢掉了左右两侧。
   - **最小反例**：官方 7 元素样例首稿仅交换一对元素，输出 `105, 102, 108, 104, 103, 107, 101` 仍未排序。
2. **首稿踩中 `arr + p` 枢轴指针陷阱（首稿第 29/32 行）**：
   - 写前虽已口述“房间里人会换走”，首稿编码仍惯性写成 `cmp_player(arr + i, arr + p)`；订正版改为值拷贝 `Player pivot = arr[p];` 后传 `&pivot`。
3. **对外接口边界防御与编译旧文件习惯**：
   - 首稿 `swap_players` 缺 `NULL`/自交换判空，`print_players` 用 `do-while` 导致 `NULL` 或 `n <= 0` 直接空指针解引用或无限越界（订正首轮仍漏判 `arr == NULL || n < 1`，补齐后通过 UBSan）。
   - 订正完另存 `edited-2026-12-17-1644.c` 后，终端按上键仍重新编译了旧原稿 `attempt-2026-12-17-1644.c`，一度误以为订正稿不排序——**另存新文件后编译命令必须核对源文件名**。
4. **未阻塞细节备忘**：
   - `main` 第 82 行 `scanf("%d", &n);` 未检查 `!= 1`（遇到纯空 EOF 输入时防御更稳），留待第 4 单元文件 I/O 专项统一固化。

## 独立验收结果

- 编译：`clang -std=c99 -Wall -Wextra -Werror -pedantic -Wvla`（ASan/UBSan 与 `-O2` 双跑）零警告、零报错。
- 端到端 CLI 逐字节验收：官方样例 + 学生 5 组自测（含 `n = 50000` 全相等）全部 `diff` 零差异通过。
- **独立拆分、零 `malloc` 追踪与压力验收**（`.build/u3b/test_u3b_quick.c`，ASan/UBSan 与 `-O2` 双跑）：
  - `cmp_player`（含 `INT_MIN`/`INT_MAX` 防溢出）与 `swap_players`（`NULL` 与自交换）全过；
  - 独立调用 `partition_range(arr, 2, 7)` 与 `quick_sort_range(arr, 3, 8)`：满足 `2 <= p < 7`、分区序不变式、2 元素有序/逆序/全相等、区间外哨兵零篡改、**0 次 `malloc`/`free`**；
  - `quick_sort_players(NULL, ...)`、`n = 0/1`、`print_players(NULL, 0/5)`、`print_players(arr, 0/-3)` 在 ASan/UBSan 下零 UB 零崩溃；
  - **300 组随机对拍**（宽随机 / 多平局 / 全相等 / 已排序 / 逆序 5 种分布，对比 `qsort` + 多重集哈希校验）：100% 精确一致，每次排序 **0 次 `malloc`/`free`**；
  - **`n = 50000` 防退化性能压测**（全部 **0 次 `malloc`/`free`**）：
    - `-O2`：有序 **1.51 ms**、逆序 **1.42 ms**、全相等 **2.54 ms**、少不同值 **4.42 ms**、随机 **6.48 ms**；
    - ASan/UBSan：有序 **11.67 ms**、逆序 **12.13 ms**、全相等 **27.81 ms**、少不同值 **27.59 ms**、随机 **21.41 ms**。

## 复查计划

- 本次属提示 4 订正通过，不记独立过关。
- **24 小时闭卷重写**：最早 **2026-12-18 18:09**（重点检验零提示写对值拷贝 `Player pivot`、Hoare `while (i < j)` + `if (i < j)` 返回 `j`、5 行 `[left, p]` / `[p + 1, right]` 递归、对外判空及 `const Player *` 遍历；按 12-17～12-21 考前收官排期合并进 12-19 综合程序 / 12-20 限时模拟验收）。
- **下一项纯 C 内容（12-18）**：**第 4 单元（A）纯 C 文件 I/O 专项**（`fopen`/`fclose` 判空、`fscanf`/`fgets` 正确循环杜绝 `while (!feof)`、空文件与末行无换行、`int` 接 `fgetc`/`getchar` 判 `EOF`、结构体存盘与读回）。
