# Unit 3B: Contest Leaderboard — Hand-Written Quick Sort

## Background

A programming contest records participant submissions. Each participant record contains three fields:

```c
typedef struct {
    int id;          /* integer participant ID */
    char name[32];   /* single-word handle, no spaces, max 31 chars */
    int score;       /* integer score (may be negative, zero, or positive) */
} Player;
```

Write a **pure ISO C99** program (`attempts/attempt-YYYY-MM-DD-HHMM.c`) that reads `n` player records into a dynamically allocated array (`malloc`), sorts them **in-place** using **hand-written Quick Sort**, prints the sorted leaderboard, and frees all allocated memory before exiting.

### Sorting Rule

Sort all records by two keys:
1. Primary key: **`score` in descending order** (higher `score` comes first).
2. Secondary key: if two players have the same `score`, sort by **`id` in ascending order** (smaller `id` comes first).

### Restrictions

- Do **not** use `qsort` or any library sorting function.
- Your Quick Sort must be **in-place**: do **not** call `malloc` or `free` inside any sorting or partitioning function.
- Your implementation must run in `O(n log n)` average time and must **not** degrade to `O(n^2)` or stack overflow on **already sorted**, **reverse sorted**, or **all-equal** arrays (tested up to `n = 50000`).
- Do **not** use variable-length arrays (VLAs) or C++ features.

## Required Function Prototypes

You must implement and use the following exact C99 function prototypes (do **not** change parameter types or return types; an automated test harness will call each function independently and track `malloc`/`free` calls):

```c
int cmp_player(const Player *a, const Player *b);
void swap_players(Player *a, Player *b);
int partition_range(Player *arr, int left, int right);
void quick_sort_range(Player *arr, int left, int right);
void quick_sort_players(Player *arr, int n);
void print_players(const Player *arr, int n);
```

### Function Specifications

1. **`cmp_player(const Player *a, const Player *b)`**
   - Compares `*a` and `*b` according to the sorting rule (`score` descending, then `id` ascending).
   - Returns:
     - a **negative** integer (e.g. `-1`) if `*a` should come **before** `*b`,
     - `0` if `*a` and `*b` have the same `score` and the same `id`,
     - a **positive** integer (e.g. `1`) if `*a` should come **after** `*b`.
   - Avoid signed integer subtraction overflow (compare with `<` / `>` rather than `b->score - a->score`).

2. **`swap_players(Player *a, Player *b)`**
   - If `a == NULL || b == NULL || a == b`, safely do nothing.
   - Otherwise, swaps the two `Player` structs pointed to by `a` and `b`.

3. **`partition_range(Player *arr, int left, int right)`**
   - **Defensive guard**: If `arr == NULL || left >= right`, safely do nothing and return `left`.
   - **Task (Hoare two-pointer partition)**: Partitions the subarray `arr[left .. right]` **in-place** using `cmp_player` and `swap_players`, and returns a split index `p` satisfying ALL of the following postconditions:
     1. **Strict split**: `left <= p < right` (so both `arr[left .. p]` and `arr[p + 1 .. right]` are non-empty and strictly smaller than `arr[left .. right]`).
     2. **Partition order**: For every `x` in `[left, p]` and every `y` in `[p + 1, right]`, `cmp_player(&arr[x], &arr[y]) <= 0`.
     3. **Permutation & boundary**: `arr[left .. right]` is a permutation of its original elements; elements **outside `[left, right]`** must **not** be modified.
   - **Performance requirement**: Must avoid `O(n^2)` splits on already-sorted, reverse-sorted, and all-equal subarrays (e.g. choose the middle element `arr[left + (right - left) / 2]` by value as pivot, and use strict `< 0` / `> 0` scan conditions).
   - **Important**: Do **not** call `malloc`/`free` or print inside `partition_range`.

4. **`quick_sort_range(Player *arr, int left, int right)`**
   - Recursively sorts `arr[left .. right]` in-place using `partition_range`.
   - Base case: if `arr == NULL || left >= right`, return immediately.
   - Otherwise, compute `int p = partition_range(arr, left, right);`, and recursively sort `[left, p]` and `[p + 1, right]`.
   - **Important**: Do **not** call `malloc`/`free` inside `quick_sort_range`.

5. **`quick_sort_players(Player *arr, int n)`**
   - Entry function for sorting `arr[0 .. n - 1]`.
   - If `arr == NULL || n <= 1`, return immediately.
   - Calls `quick_sort_range(arr, 0, n - 1)`.
   - Must perform **zero** `malloc`/`free` calls.

6. **`print_players(const Player *arr, int n)`**
   - If `arr == NULL || n <= 0`, prints nothing.
   - Otherwise, traverses `arr[0 .. n - 1]` using a `const Player *` pointer (`p`, `end`) and prints one player per line:
     ```text
     <id> <name> <score>
     ```

## Input Format (`main`)

- First line: an integer `n` (`0 <= n <= 100000`).
- Next `n` lines: each line contains `id name score`, separated by spaces.

In `main`:
- When `n > 0`, dynamically allocate `arr` with `malloc` (check for `NULL`), read all `n` players (use `%31s` for `name`), call `quick_sort_players(arr, n)`, call `print_players(arr, n)`, and `free(arr)` before returning `0`.
- When `n == 0`, print nothing and return `0` cleanly.

## Output Format (`main`)

- `n` lines, each `<id> <name> <score>`, sorted by `score` descending, then `id` ascending.
- If `n == 0`, output nothing.

## Sample Input

```text
7
105 Alice 85
102 Bob 92
108 Carol 85
101 Dave 0
104 Eve 92
107 Frank -10
103 Grace 85
```

## Sample Output

```text
102 Bob 92
104 Eve 92
103 Grace 85
105 Alice 85
108 Carol 85
101 Dave 0
107 Frank -10
```

## Diagnostic Checkpoints

1. **Before coding**:
   - With Hoare recursion on `[left, p]` and `[p + 1, right]`, why must `p` satisfy `left <= p < right`? Give a 2-element counterexample showing how choosing `arr[right]` as the pivot causes infinite recursion.
   - Why must we store `Player pivot = arr[mid];` **by value** instead of `Player *pivot = &arr[mid];`? And why should `cmp_player` avoid `return b->score - a->score;`?
   - Compare Quick Sort with yesterday's Merge Sort in terms of extra heap memory (`malloc`) and stability. On an all-equal array (`n = 50000`), why do strict `< 0` / `> 0` conditions keep recursion balanced while `<= 0` / `>= 0` fails?
2. **Self-test & compilation hygiene**:
   - Compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic -Wvla -fsanitize=address,undefined` **after every edit** before reporting.
   - Your own tests must cover: `n = 0`, `n = 1`, all equal `(score, id)`, already sorted, reverse sorted, and tied `score` with mixed/negative values.
3. **Independent verification**: Tutor will independently test `cmp_player` (including `INT_MIN`/`INT_MAX` overflow resistance), `swap_players` (including `NULL` and self-swap), `partition_range` (including subranges with `left > 0` to verify elements outside `[left, right]` are untouched and `left <= p < right` + partition invariant hold), `quick_sort_range`, `quick_sort_players` (0 `malloc`/`free` calls), 300 random stress tests against reference sort, and `n = 50000` sorted / reverse / all-equal / random performance tests.
