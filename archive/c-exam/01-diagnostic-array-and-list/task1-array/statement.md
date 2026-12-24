# Task 1: Lab Equipment Inventory — Struct Array, Selection Sort & Deduplication

## Background

A university laboratory maintains an inventory of testing equipment. Each record contains three fields:

```c
typedef struct {
    int id;          /* unique positive integer ID */
    char model[32];  /* single-word model name, no spaces, max 31 chars */
    int power;       /* rated power in watts (positive integer) */
} Equipment;
```

Write a **pure ISO C99** program (`attempts/attempt-YYYY-MM-DD-HHMM.c`) that reads `n` equipment records into a struct array, sorts them with **selection sort** using pointer operations, prints the sorted list, then deduplicates records by `model` keeping the highest `power` per model, and prints the remaining records.

## Required Function Prototypes

You must implement and use the following exact C99 function prototypes (do **not** change parameter types or return types; an automated test harness may call each function independently):

```c
void swap_equipment(Equipment *a, Equipment *b);
void selection_sort_equipment(Equipment *arr, int n);
int deduplicate_keep_max(Equipment *arr, int n);
void print_equipment(const Equipment *arr, int n);
```

### Function Specifications

1. **`swap_equipment(Equipment *a, Equipment *b)`**
   - Swaps the two `Equipment` structs pointed to by `a` and `b`.

2. **`selection_sort_equipment(Equipment *arr, int n)`**
   - Sorts the `n` records in `arr` in-place using **selection sort** (use pointer traversal / pointer parameters and call `swap_equipment` when swapping).
   - Sorting order:
     1. **Primary key**: `model` in **descending** lexicographical order (`strcmp(a->model, b->model) > 0` comes first).
     2. **Secondary key**: when `model` is identical, `power` in **ascending** order (`a->power < b->power` comes first).
     3. **Tertiary key**: when both `model` and `power` are identical, `id` in **ascending** order (`a->id < b->id` comes first).
   - Must safely do nothing when `n <= 1`.

3. **`deduplicate_keep_max(Equipment *arr, int n)`**
   - **Precondition**: `arr[0 .. n - 1]` is **already sorted** according to the exact specification of `selection_sort_equipment` above (this function may be called independently in tests without calling your sort function).
   - **Task**: For each distinct `model`, keep **only one** record — the record with the **maximum `power`** in that `model` group.
   - **Tied-maximum rule**: If multiple records of the same `model` tie for the maximum `power`, keep the **last** one in the sorted order (equivalently, the one with the largest `id`).
   - **In-place compaction & return value**: Store the kept records contiguously in `arr[0 .. new_n - 1]`, preserving the `model`-descending order, and **return `new_n`** (return `0` if `n <= 0`).
   - **Important**: Do **not** print anything inside `deduplicate_keep_max`. The caller reads `arr[0 .. new_n - 1]` strictly using the returned count.

4. **`print_equipment(const Equipment *arr, int n)`**
   - Traverses `arr[0 .. n - 1]` using a pointer (`const Equipment *p`) and prints one record per line in the format:
     ```text
     <id> <model> <power>
     ```
   - Prints nothing if `n <= 0`.

## Input Format (`main`)

- First line: an integer `n` (`0 <= n <= 100`).
- Next `n` lines: each line contains `id model power`, separated by spaces.

## Output Format (`main`)

1. Print one line `SORTED:` followed by all `n` sorted records (via `print_equipment`).
2. Call `int m = deduplicate_keep_max(arr, n);`.
3. Print one line `DEDUP_COUNT: <m>` followed by the `m` remaining records (via `print_equipment`).

## Sample Input

```text
6
104 Sensor 150
101 Router 120
102 Sensor 80
105 Laser 300
103 Router 60
106 Sensor 150
```

## Sample Output

```text
SORTED:
102 Sensor 80
104 Sensor 150
106 Sensor 150
103 Router 60
101 Router 120
105 Laser 300
DEDUP_COUNT: 3
106 Sensor 150
101 Router 120
105 Laser 300
```

## Diagnostic Checkpoints (Before & After Coding)

1. **Before coding**: State in your own words what `SORTED:` and `DEDUP_COUNT:` should look like for `n = 0`, `n = 1`, and a group with tied maximum `power`.
2. **Self-test**: Compile with `clang -std=c99 -Wall -Wextra -fsanitize=address,undefined`, run the sample plus your own edge cases (including `n = 0`, `n = 1`, all identical `model`, and tied maximum `power`).
3. **Independent verification**: Tutor will test `selection_sort_equipment` and `deduplicate_keep_max` **separately** (passing pre-sorted arrays directly to `deduplicate_keep_max` and verifying its return value).
