# Mock Task 1: Campus Weather Stations — Struct Array, In-Place Quick Sort & Zone Deduplication

## Background

A university meteorological network records readings from campus weather stations. Each station record has three fields:

```c
typedef struct {
    int id;          /* integer station ID */
    char zone[32];   /* single-word zone name, no spaces, max 31 chars */
    int temp;        /* temperature in tenths of C (may be negative, zero, or positive) */
} Station;
```

Write a **pure ISO C99** program (`attempts/attempt-YYYY-MM-DD-HHMM.c`) that reads `n` station records into a dynamically allocated array, sorts them **in place** using a **hand-written Quick Sort**, prints the sorted list, compacts the array in place to keep only the highest-temperature station per zone, and prints the remaining records.

## Restrictions

- Pure ISO C99 only (`clang -std=c99 -Wall -Wextra -Werror -pedantic -Wvla`).
- Do **not** use `qsort` (or any library sort), VLAs, C++ features, or non-standard POSIX extensions.
- `quick_sort_stations` must be **in-place** (`0` calls to `malloc`/`calloc`/`realloc`).
- Free all heap memory on every exit path.

## Required Function Prototypes

Implement and use these exact C99 function prototypes (do **not** change parameter types or return types; an automated test harness calls each function independently):

```c
void swap_station(Station *a, Station *b);
int cmp_station(const Station *a, const Station *b);
void quick_sort_stations(Station *arr, int n);
int deduplicate_keep_max_temp(Station *arr, int n);
void print_stations(const Station *arr, int n);
```

*(You may define any `static` helper functions you need.)*

### Function Specifications

1. **`swap_station(Station *a, Station *b)`**

   - If `a == NULL || b == NULL || a == b`, safely do nothing.
   - Swaps the two `Station` structs pointed to by `a` and `b`.
2. **`cmp_station(const Station *a, const Station *b)`**

   - Returns a negative integer if `*a` should appear before `*b`, a positive integer if `*a` should appear after `*b`, and `0` if all three keys are equal.
   - Total ordering:
     1. **Primary key**: `zone` in **ascending** lexicographical order (`strcmp`).
     2. **Secondary key**: when `zone` is identical, `temp` in **ascending** order (`a->temp < b->temp` comes first).
     3. **Tertiary key**: when both `zone` and `temp` are identical, `id` in **ascending** order (`a->id < b->id` comes first).
   - Must work safely across the full signed 32-bit `int` range (`INT_MIN` to `INT_MAX`) without signed integer overflow.
3. **`quick_sort_stations(Station *arr, int n)`**

   - If `arr == NULL || n <= 1`, safely do nothing.
   - Sorts `arr[0 .. n - 1]` **in place** according to `cmp_station` using a **hand-written Quick Sort** (`0` heap allocations inside sort), calling `cmp_station` and `swap_station`.
   - Must handle already-sorted, reverse-sorted, and all-equal inputs up to `n = 50000` without $O(n^2)$ degradation or stack overflow.
4. **`deduplicate_keep_max_temp(Station *arr, int n)`**

   - If `arr == NULL || n <= 0`, return `0`.
   - **Precondition**: `arr[0 .. n - 1]` is **already sorted** according to `cmp_station` (tests may call this function independently on pre-sorted arrays without calling your sort function).
   - **Task**: For each distinct `zone`, keep **only one** record — the one with the **maximum `temp`** in that `zone`.
   - **Tied-maximum rule**: If multiple records of the same `zone` tie for the maximum `temp`, keep the **last** one in the sorted order (equivalently, the one with the largest `id`).
   - **In-place compaction & return value**: Store the kept records contiguously in `arr[0 .. new_n - 1]`, preserving the `zone`-ascending order, and **return `new_n`**.
   - Do **not** print inside `deduplicate_keep_max_temp`.
5. **`print_stations(const Station *arr, int n)`**

   - If `arr == NULL || n <= 0`, safely do nothing.
   - Traverses `arr[0 .. n - 1]` using a `const Station *` pointer and prints one record per line:
     ```text
     <id> <zone> <temp>
     ```

## Input & Output Format (`main`)

1. Read `n` (`0 <= n <= 50000`) from `stdin` with `scanf("%d", &n)`.
   - If `scanf` does not return `1` or `n < 0`, print `INVALID INPUT` and return `0`.
2. If `n > 0`, dynamically allocate space for `n` `Station` records with `malloc`, and read `n` lines of `<id> <zone> <temp>` (`scanf("%d %31s %d", ...)`).
   - If reading any record fails (`scanf != 3`), free the array, print `INVALID INPUT`, and return `0`.
3. If `n == 0`, keep `arr = NULL`.
4. Print `SORTED:`, call `quick_sort_stations(arr, n)`, and call `print_stations(arr, n)`.
5. Call `int m = deduplicate_keep_max_temp(arr, n);`.
6. Print `PEAK_COUNT: <m>` and call `print_stations(arr, m)`.
7. Free `arr` (setting it to `NULL`) and return `0`.

## Sample Input

```text
7
205 North -15
201 South 120
203 North 35
204 East -80
202 North 35
207 South -5
206 East -80
```

## Sample Output

```text
SORTED:
204 East -80
206 East -80
205 North -15
202 North 35
203 North 35
207 South -5
201 South 120
PEAK_COUNT: 3
206 East -80
203 North 35
201 South 120
```
