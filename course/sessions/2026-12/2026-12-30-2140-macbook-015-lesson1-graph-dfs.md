# 课程记录：015 图的存储与遍历第 1 课次（一般图邻接表与 DFS 连通块）

- 日期时间：2026-12-30 19:44 ～ 21:40
- 设备：MacBook
- 当前阶段：阶段 4 第 11 周（期末周 GPA 优先，用机动预算顺接，不删课）· 015 图的存储与遍历第 1 课次
- 本次目标：完成时间、空档与仓库提交核对，开启 015 第 1 课次，掌握一般无向图邻接表建图、`vis[]` 防死循环、外层 `1..n` 循环与 DFS 连通块统计，并完成练习题 `038` 首次独立实现与验收

## 学生作答与证据

- 独立用时：
  - `038` 初稿：自建文件 `20:36` 至 `21:17` 提问历经约 **40 分钟**（未另报纯编码计时）；
  - 定位并解析 ASan 现场后订正 + 实跑 5 组用例：**约 4 分钟**（`21:33` → `21:37` 落盘，随后实跑完毕）。
- 最高提示等级：**4**（开课诊断纠偏无向图度数定义与重边/自环影响；写前口述提醒 `dfs` 中 `adj`/`comp` 同样需加 `&` 以及可打印 `adj[]` 自查；初稿 4 级定位两处错误区域——输出 `fin` 内层循环与 `main()` 的 `n/m` 互换——并解释 Apple Clang `libc++` 放行 `std::move` 的跨平台坑与 ASan `container-overflow` 越界过程，全部代码修改由学生独立完成）
- 完成情况：
  - **开课前核对**：实测 `date` 为 `2026-12-30 19:44 CST`；核对 12-24 两次仓库整理提交（`f1e220c`、`8911237`）未改动教学评估记录、无开放提案；学生确认 12-23 晚至今 7 天因期末未碰算法（仅 1 周低于 8 小时，暂不调整课表，待 1-8 寒假恢复节奏），同意直接开启 015 第 1 课次。
  - **开课诊断与建模**：学生用“马尔可夫性/树无环仅需 1 步父节点记忆，环必死循环”准确解释 `v == p` 失效，正确点出非连通图里的孤立点 `3` 及 `vis[]` 拦截重边/自环；教师补清无向图度数与有向图入/出度概念，说明重边/自环对遍历无害但对度数题需审题。写前口述准确判断外层 `1..n` 扫描无需块间排序、单块需排序且因先输出 `cnt` 需暂存所有块。
  - **练习 `038` 实现与验收**：
    - 新建题面 `problems/course/038-graph-connected-components/statement.md` 并更新 `problems/course/README.md`。
    - 学生首次作答 `attempt-2026-12-30-2036.cpp`（原稿保留）一次写对核心 4 参 `dfs`（进入即标 `vis[i] = 1`、`&` 引用传参）、外层 `1..n` 枚举与块内 `sort`，主动用 `-fsanitize=address,undefined -Wall -Wextra -Werror -O2 -std=c++03` 编译，因第 33 行 `for(j = 0; j < (int)fin[i].size(); i++)` 误写 `i++` 触发 `container-overflow`（输出 `1 4 7` 后中止）而误判二维 `vector` 不可行，同时存在 `main()` 里 `a(m + 1)` / `for (i < n)` 的 `n/m` 互换、`std::move`（C++11）、尾随空格与冗余 `<queue>`。
    - 经 4 级定位与 ASan 越界轨迹拆解后，学生 4 分钟独立完成 `edited-2026-12-30-2036.cpp`，采用 C++03 零拷贝写法 `fin.push_back(vector<int>()); dfs(a, vis, fin.back(), i);`，补 `const`、去 `<queue>`、修清 `n/m` 与行尾空格。
    - 学生自测：实跑官方样例及 4 组自构边界输入（`7 0` 全孤立点、`3 3` 三角形环、`5 4` 重边+双自环+孤立点、`1 3` 单点三重自环），全部输出准确（因晚间疲劳未另附书面手算预期与理由）。
    - 教师严格验收（`edited-2026-12-30-2036.cpp`）：严格 C++03（`-Wall -Wextra -Werror -Wpedantic -Wno-long-long -Wfloat-conversion -fsanitize=address,undefined -O2`）与 C++17（`-Wall -Wextra -Werror -Wfloat-conversion -O2`）零警告；12/12 固定边界、300/300 随机一般图独立并查集对拍及 4 组 `n = 10000, m = 50000` 满规模压测（含最坏深度 10000 纯链与星形重边风暴）**逐字节精确通过**。
- 相关文件：
  - `problems/course/038-graph-connected-components/statement.md`（新建）
  - `problems/course/038-graph-connected-components/attempts/attempt-2026-12-30-2036.cpp`（首次真实作答，原稿保留）
  - `problems/course/038-graph-connected-components/attempts/edited-2026-12-30-2036.cpp`（当次订正通过版）
  - `problems/course/038-graph-connected-components/review.md`（新建）
  - `problems/course/README.md`（登记 038）

## 诊断

- 已经做对：
  - 准确把握树与一般图防死循环的本质差异，核心一般图 DFS 与外层 `1..n` 连通块收集框架一次写对；
  - 主动带 ASan/UBSan + `-Werror` 编译，能追问工具链底层原因（Apple Clang `libc++` C++03 扩展与 ASan `container-overflow` 原理）；
  - 定位后迅速独立修完所有错误，采用干净的 C++03 零拷贝写法，并主动设计出 `1 3` 单点三重自环的高质量边界测试。
- 第一处关键错误：
  - 输出 `fin` 的内层循环把 `j++` 误写成 `i++`（引发 ASan `container-overflow`，误以为二维 `vector` 不可行）；
  - `main()` 将邻接表大小 `n + 1` 与读边次数 `m` 写反（被 `7 7` 样例掩盖）。
- 错误类别：实现（循环变量笔误与 `n/m` 混淆、C++11 `std::move`） / 调试（看懂 ASan 报告后即可自定位，晚间疲劳导致肉眼漏看 `i++`）
- 最小反例：
  - 样例 `7 7` 触发第 33 行 `i++` 越界（印出 `1 4 7` 后 `container-overflow`）；
  - `7 0` 击穿 `a(m + 1)` 与 `for (i < n)` 的 `n/m` 互换；
  - `1 3 / 1 1, 1 1, 1 1` 验证 `m > n` 且自环重边场景。

## 掌握变化

- 新掌握：无（015 第 1 课次首次学习闭环完成，累计提示 4，暂不记掌握）。
- 仍在学习：
  - 一般图遍历与建图细节（牢记邻接表按顶点数 `n + 1` 开、读边按 `m` 读，区分 Apple Clang `libc++` 放行与严格 C++03 可移植性）；
  - 读懂 ASan 报错并结合打印中间状态快速自定位循环笔误；
  - 写代码/跑测试前先写简短预期，避免疲劳编码。
- 需要延迟复习：
  - **`038` 24 小时闭卷重写**：不早于 `2026-12-31 21:40`（写入 `problems/course/038-graph-connected-components/reviews/`）；
  - **待穿插短复查**：014 树 15～20 分钟零提示短检验（冲 8/10 掌握）与 CCPC L「均衡切割」7 天延迟重写（12-03 已解锁）。

## 下一步

1. **推进 015「图的存储与遍历」第 2 课次**：一般图 BFS 无权单源最短路与 `pre[]` 路径还原（开课前落盘 `problems/course/039-graph-bfs-shortest-path/statement.md`，讲义见 `lessons/15-graph-representation-and-traversal.md` 第 2 课次）。
2. **到期复查穿插**：`2026-12-31 21:40` 后安排 `038` 24 小时闭卷重写，并择时穿插 ① 014 零提示短检验 与 ② CCPC L 7 天延迟重写。
