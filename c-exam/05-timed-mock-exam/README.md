# Unit 5: Timed Zero-Hint Mock Exam (Two-Task Pure C99)

## Exam Rules

- **Closed-book & zero-hint**: Do **not** view previous `c-exam/` attempts, `review.md` files, notes, or external references once the timer starts.
- **Timing**: Start the clock the moment you open `task1-array-sort-dedup/statement.md` or `task2-file-and-list/statement.md`. Record:
  1. Start time;
  2. Task 1 completion time (after your own tests pass);
  3. Task 2 completion time (after your own tests pass);
  4. Optional packaging check time (if practiced).
- **Source file paths** (preserve your genuine timed submission; do not overwrite after time expires):
  - Task 1: `c-exam/05-timed-mock-exam/task1-array-sort-dedup/attempts/attempt-YYYY-MM-DD-HHMM.c`
  - Task 2: `c-exam/05-timed-mock-exam/task2-file-and-list/attempts/attempt-YYYY-MM-DD-HHMM.c`
- **Compiler baseline (strict ISO C99, Dev-C++ / MinGW GCC compatible)**:
  ```sh
  clang -std=c99 -Wall -Wextra -Werror -pedantic -Wvla -fsanitize=address,undefined <file.c> -o .build/mock_out
  ```
  *(Also run a plain `-std=c99 -Wall -Wextra -Werror -pedantic -Wvla -O2` build before submitting to confirm Dev-C++ standard compliance without sanitizer flags.)*
- **Restrictions**:
  - Pure ISO C99 only. No C++ syntax, no `qsort`, no VLAs, no non-standard POSIX extensions (`getline`, `strdup`, `gets`).
  - Do **not** alter any required function prototype (an independent test harness calls every function directly and tracks `malloc`/`free` and `fopen`/`fclose`).

## Optional Submission-Packaging Rehearsal (Outside Git)

If your 2026-12-22 exam requires `.c` source files + compiled executable + a Word document containing source code and terminal screenshots, rehearse the checklist once in `.build/mock-submit-practice/` using a **fictional student ID and name** (e.g., `20260000_ZhangSan`, **never** real personal info, and **never** commit `.exe`, binaries, screenshots, or `.docx` into git):

1. Both `.c` files compile cleanly with zero warnings and run from the exact saved paths.
2. Each program is re-run on the sample input + at least 2 boundary cases so console output is clearly visible for screenshots.
3. Verify the exact filenames in your submission folder match the exam naming rules before zipping/uploading.
4. Keep track of how many minutes packaging takes (reserve 10–15 minutes at the end of the real exam!).
