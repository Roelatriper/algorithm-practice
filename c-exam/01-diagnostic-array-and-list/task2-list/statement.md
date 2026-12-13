# Task 2: Lab Equipment Inventory — Singly Linked List Creation & Pointer Lookup

## Background

Using the same laboratory equipment fields as Task 1, store the inventory in a dynamically allocated **singly linked list**:

```c
typedef struct EquipNode {
    int id;
    char model[32];
    int power;
    struct EquipNode *next;
} EquipNode;
```

Write a **pure ISO C99** program (`attempts/attempt-YYYY-MM-DD-HHMM.c`) that builds the linked list from standard input, answers ID lookup queries using pointer traversal, and frees all allocated memory before exiting.

## Required Function Prototypes

You must implement and use the following exact C99 function prototypes (do **not** change parameter types or return types; an automated test harness may inspect returned pointers directly):

```c
EquipNode *create_list(int n);
EquipNode *find_by_id(EquipNode *head, int target_id);
void free_list(EquipNode *head);
```

### Function Specifications

1. **`create_list(int n)`**
   - Reads `n` equipment records (`id model power`) from `stdin` (`n >= 0`).
   - Dynamically allocates each `EquipNode` with `malloc` (check for `NULL`) and links them in **the exact input order** (tail insertion using `head` and `tail` pointers; the last node's `next` must be `NULL`).
   - Returns the head pointer `EquipNode *` (`NULL` if `n <= 0`).

2. **`find_by_id(EquipNode *head, int target_id)`**
   - Traverses the list starting from `head` using a pointer (`EquipNode *p`).
   - If a node satisfies `p->id == target_id`, returns **that exact original node pointer** (do **not** allocate or return a copy).
   - If no node matches (or `head == NULL`), returns `NULL`.
   - Do **not** print inside `find_by_id`.

3. **`free_list(EquipNode *head)`**
   - Frees every dynamically allocated node in the list safely (never dereference a pointer after `free`).
   - Must safely do nothing if `head == NULL`.

## Input Format (`main`)

- First line: an integer `n` (`0 <= n <= 100`).
- Next `n` lines: `id model power`, separated by spaces (IDs are distinct positive integers).
- Next line: an integer `q` (`0 <= q <= 100`), the number of lookup queries.
- Next `q` lines: one integer `target_id` per line.

## Output Format (`main`)

For each query `target_id`, call `EquipNode *res = find_by_id(head, target_id);`:

- If `res != NULL`, print:
  ```text
  FOUND: <id> <model> <power>
  ```
- If `res == NULL`, print:
  ```text
  NOT FOUND
  ```

Finally, call `free_list(head);` before `main` returns `0`.

## Sample Input

```text
4
104 Sensor 150
101 Router 120
105 Laser 300
103 Router 60
4
104
103
105
999
```

## Sample Output

```text
FOUND: 104 Sensor 150
FOUND: 103 Router 60
FOUND: 105 Laser 300
NOT FOUND
```

## Diagnostic Checkpoints

1. **Boundary cases**: Your self-tests must cover:
   - Empty list (`n = 0`) with a query;
   - Single-node list (`n = 1`) with both hit and miss;
   - Head node hit, middle node hit, tail node hit, and non-existent ID (`NULL`).
2. **Pointer & memory check**: Compile with `clang -std=c99 -Wall -Wextra -fsanitize=address,undefined` and verify zero warnings, zero invalid reads/writes, and zero memory leaks.
3. **Independent verification**: Tutor will verify that `create_list` preserves input order and terminates with `NULL`, and that `find_by_id` returns the **exact original node address** (`res == expected_node_ptr`) on hit and `NULL` on miss.
