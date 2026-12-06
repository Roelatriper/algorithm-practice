# 题目与作答索引

`problems/` 保存题目、学生真实作答、订正和验证证据，不等于“当前待做题单”。当前任务始终以 [`../course/STATE.md`](../course/STATE.md) 为准。

## 三个稳定分区

| 目录 | 职责 | 是否自动进入课程 |
|---|---|---|
| [`course/`](course/) | Tutor 按课程顺序布置的训练、重写和迁移题；早期阶段收在 `course/archive/` | 是，由 `STATE.md` 指定当前题 |
| [`online-judges/`](online-judges/) | 平时散刷的在线题库单题（按平台分目录，如 `luogu/`） | 否，按课程需要选取 |
| [`contests/`](contests/) | 整场比赛（含周短赛、校队往届题、CCPC/CF/牛客）及所有赛后补题 | 否，只作诊断、模拟或赛后复盘 |

## 单题目录约定（2026-12-06 起全仓统一）

```text
problem-name/
├── statement.md        # 题面（统一文件名，不再使用 discription/problem.md）
├── review.md           # 当前结论、错误证据、提示等级和复查计划
├── solution.cpp        # 可选：学生订正终版或明确标注的参考实现
├── attempts/           # 首次学习轮作答与当次订正：attempt-YYYY-MM-DD-HHMM.cpp / edited-YYYY-MM-DD-HHMM.cpp
├── reviews/            # 后期复习/延迟重写及当次订正：attempt-YYYY-MM-DD-HHMM.cpp / edited-YYYY-MM-DD-HHMM.cpp
├── tests/              # 测试记录(tests-*.md)、样例(.in/.out)、对拍/生成器源码
└── variants/           # 同模型小变式迁移题（每个 YYYY-MM-DD-<slug>/ 遵循同样结构）
```

不是每题都必须拥有全部文件或子目录。首次代码放 `attempts/`，后期复习重写放 `reviews/`，题目根目录只保留 `statement.md`、`review.md` 和可选的 `solution.cpp`。比赛目录中每道有作答的题按题号建子目录（如 `A/`、`L/`），内部同样遵循本结构。

## 旧路径迁移对照

历史 `course/sessions/` 保留当时路径，不回写历史记录。查找旧记录时按下列规则转换：

### 2026-10-14 首次分区

```text
problems/006-... 至 problems/015-...  -> problems/course/...
problems/P... 与 problems/1427-...   -> problems/online-judges/luogu/...
problems/team-selection/             -> problems/contests/team-selection-2026/
problems/nowcoder-141092*/           -> problems/contests/nowcoder-141092/
根目录早期诊断源码                    -> problems/course/000-initial-diagnostic/
```

### 2026-12-06 目录归档与全仓命名统一

```text
problems/course/000-initial-diagnostic/                  -> problems/course/archive/stage0-diagnostic/000-initial-diagnostic/
problems/course/006-... 至 009-...                       -> problems/course/archive/stage1-basics/...
problems/course/010-... 至 014-...                       -> problems/course/archive/stage2-search/...
problems/course/015-... 至 020-...                       -> problems/course/archive/stage3-models/...
problems/course/032-weekly-short-contest-2026-11-13/     -> problems/contests/weekly-short-2026-11-13/
problems/online-judges/ccpc-jingzhou-l/                  -> problems/contests/ccpc-round-jingzhou/formal/L/
problems/contests/ccpc-round-jingzhou/formal/training/a_after/ -> problems/contests/ccpc-round-jingzhou/formal/A/attempts/
problems/online-judges/luogu/P1162-color/                -> 合并至 problems/online-judges/luogu/P1162-fill-color/
problems/online-judges/luogu/P1443-horse-traversal/P1443-horse/ -> 拍平至 problems/online-judges/luogu/P1443-horse-traversal/
各题根目录 attempt*.cpp / edited*.cpp                    -> 对应题目的 attempts/
各题后期复写与 review/ 目录                              -> 对应题目的 reviews/（保留日期命名）
各题对拍器（stress_tester.cpp）与样例（samples/、.in/.out）-> 对应题目的 tests/
```
