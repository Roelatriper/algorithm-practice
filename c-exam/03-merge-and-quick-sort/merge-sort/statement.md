# Unit 3A: Warehouse Order Sorting — Hand-Written Merge Sort

## Background

A warehouse processes a batch of customer orders. Each order contains three fields:

```c
typedef struct {
    int id;          /* unique positive integer order ID */
    char item[32];   /* single-word item name, no spaces, max 31 chars */
    int price;       /* non-negative integer price */
} Order;
```

Write a **pure ISO C99** program (`attempts/attempt-YYYY-MM-DD-HHMM.c`) that reads `n` orders into a dynamically allocated array (`malloc`), sorts them in **non-decreasing (ascending) order of `price`** using **hand-written Merge Sort**, prints the sorted orders, and frees all allocated memory before exiting.

**Restrictions**:
- Do **not** use `qsort` or any library sorting function.
- Your Merge Sort must be **stable**: if two orders have the same `price`, they must keep their **original relative order** from the input (do **not** tie-break by `id` or `item`).
- Do **not** use variable-length arrays (VLAs) or C++ features.

## Required Function Prototypes

You must implement and use the following exact C99 function prototypes (do **not** change parameter types or return types; an automated test harness will call each function independently and track `malloc`/`free` calls):

```c
void merge_ranges(Order *arr, Order *tmp, int left, int mid, int right);
void merge_sort_range(Order *arr, Order *tmp, int left, int right);
void merge_sort_orders(Order *arr, int n);
void print_orders(const Order *arr, int n);
```

### Function Specifications

1. **`merge_ranges(Order *arr, Order *tmp, int left, int mid, int right)`**
   - **Precondition**: `arr != NULL`, `tmp != NULL`, `0 <= left <= mid < right`, the subarrays `arr[left .. mid]` and `arr[mid + 1 .. right]` are each already sorted in non-decreasing order of `price`, and `tmp` has space for at least `right + 1` `Order` elements. (If `arr == NULL || tmp == NULL || left >= right`, safely do nothing.)
   - **Task**: Stably merge `arr[left .. mid]` and `arr[mid + 1 .. right]` using `tmp` as temporary storage, and write the merged sequence back into `arr[left .. right]`.
   - **Boundary requirement**: Elements outside `[left, right]` in `arr` must **not** be modified.
   - **Important**: Do **not** call `malloc`/`free` or print inside `merge_ranges`.

2. **`merge_sort_range(Order *arr, Order *tmp, int left, int right)`**
   - Recursively sorts `arr[left .. right]` in-place (with helper buffer `tmp`) using Merge Sort.
   - Base case: if `arr == NULL || tmp == NULL || left >= right`, return immediately.
   - Otherwise, compute `mid = left + (right - left) / 2`, recursively sort `[left, mid]` and `[mid + 1, right]`, and call `merge_ranges(arr, tmp, left, mid, right)`.
   - **Important**: Do **not** call `malloc`/`free` inside `merge_sort_range`.

3. **`merge_sort_orders(Order *arr, int n)`**
   - Entry function for sorting `arr[0 .. n - 1]`.
   - If `arr == NULL || n <= 1`, return immediately without calling `malloc`.
   - Dynamically allocates **one** temporary buffer `tmp` of `n` `Order` elements with `malloc` (if `malloc` returns `NULL`, safely return without modifying or crashing), calls `merge_sort_range(arr, tmp, 0, n - 1)`, and calls `free(tmp)` before returning.

4. **`print_orders(const Order *arr, int n)`**
   - If `arr == NULL || n <= 0`, prints nothing.
   - Otherwise, traverses `arr[0 .. n - 1]` using a `const Order *` pointer and prints one order per line:
     ```text
     <id> <item> <price>
     ```

## Input Format (`main`)

- First line: an integer `n` (`0 <= n <= 100000`).
- Next `n` lines: each line contains `id item price`, separated by spaces.

In `main`:
- When `n > 0`, dynamically allocate `arr` with `malloc` (check for `NULL`), read all `n` orders (use `%31s` for `item`), call `merge_sort_orders(arr, n)`, call `print_orders(arr, n)`, and `free(arr)` before returning `0`.
- When `n == 0`, print nothing and return `0` cleanly.

## Output Format (`main`)

- `n` lines, each `<id> <item> <price>`, sorted in non-decreasing order of `price` while preserving the input relative order of orders with equal `price`.
- If `n == 0`, output nothing.

## Sample Input

```text
7
105 Keyboard 200
101 Monitor 500
102 Mouse 200
109 Adapter 100
108 Cable 200
103 Stand 100
104 Hub 350
```

## Sample Output

```text
109 Adapter 100
103 Stand 100
105 Keyboard 200
102 Mouse 200
108 Cable 200
104 Hub 350
101 Monitor 500
```

## Diagnostic Checkpoints

1. **Before coding**:
   - Why do we allocate `tmp` **once** in `merge_sort_orders` and pass `Order *tmp` down, instead of calling `malloc`/`free` inside every `merge_ranges` call (and why not declare `Order arr[100000]` on the stack in `main`)?
   - In `merge_ranges`, what is the difference between `arr[i].price <= arr[j].price` and `arr[i].price < arr[j].price`? Give a concrete impact on the sample input above.
   - Why are there two leftover `while` loops after the main merge `while`, and which range must be copied back from `tmp` to `arr`?
2. **Self-test & compilation hygiene**:
   - Compile with `clang -std=c99 -Wall -Wextra -Werror -fsanitize=address,undefined` **after every edit** before reporting.
   - Your own tests must cover: `n = 0`, `n = 1`, all equal `price` (verify original order preserved), already sorted, reverse sorted, and duplicates with mixed prices.
3. **Independent verification**: Tutor will independently test `merge_ranges` (including subranges with `left > 0` to verify elements outside `[left, right]` are untouched), `merge_sort_range`, and `merge_sort_orders` with `malloc`/`free` tracking (exact 1 allocation per sort, zero leaks, OOM safety), stability checks, random stress tests, and `n = 50000` performance test.
