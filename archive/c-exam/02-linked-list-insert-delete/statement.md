
# Unit 2: Library Book Catalog — Singly Linked List Insertion, Deletion & Head Pointer Updates

## Background

A small library maintains a catalog of books stored in a dynamically allocated **singly linked list**, kept sorted in **strictly ascending order of `id`**:

```c
typedef struct BookNode {
    int id;                 /* unique positive integer ID */
    char title[32];         /* single-word title, no spaces, max 31 chars */
    int pages;              /* positive integer page count */
    struct BookNode *next;
} BookNode;
```

Write a **pure ISO C99** program (`attempts/attempt-YYYY-MM-DD-HHMM.c`) that processes a sequence of insert, delete, and print commands on this sorted singly linked list, and frees all allocated memory before exiting.

## Required Function Prototypes

You must implement and use the following exact C99 function prototypes (do **not** change parameter types or return types; an automated test harness will call each function independently and inspect pointers and memory allocations):

```c
BookNode *insert_sorted(BookNode *head, int id, const char *title, int pages);
int delete_by_id(BookNode **head_ref, int target_id);
void print_list(const BookNode *head);
void free_list(BookNode **head_ref);
```

### Function Specifications

1. **`insert_sorted(BookNode *head, int id, const char *title, int pages)`** *(Style 1: return updated head pointer)*

   - Maintains the list in strictly ascending order of `id`.
   - If a node with `p->id == id` **already exists**, update that node's `title` and `pages` **in place** (do **not** allocate a new node) and return `head`.
   - Otherwise, dynamically allocate one `BookNode` with `malloc` (if `malloc` returns `NULL`, leave the existing list intact and return `head`), copy `id`, `title`, and `pages` into it, insert it into the proper sorted position (empty list, before head, middle, or tail), and return the (possibly updated) head pointer.
   - Do **not** print inside `insert_sorted`.
2. **`delete_by_id(BookNode **head_ref, int target_id)`** *(Style 2: double pointer to update caller's head)*

   - If `head_ref == NULL` or `*head_ref == NULL`, return `0`.
   - Searches for the node whose `id == target_id`.
   - If found: unlinks that node from the list (updating `*head_ref` when the head node is removed), calls `free` on the removed node, and returns `1`.
   - If not found: leaves the list unchanged and returns `0`.
   - Do **not** print inside `delete_by_id`.
3. **`print_list(const BookNode *head)`**

   - If `head == NULL`, prints one line:
     ```text
     EMPTY
     ```
   - Otherwise, traverses from `head` to `NULL` and prints one book per line:
     ```text
     <id> <title> <pages>
     ```
4. **`free_list(BookNode **head_ref)`** *(Style 2: double pointer to avoid dangling head)*

   - If `head_ref == NULL`, safely does nothing.
   - Frees every dynamically allocated node in `*head_ref` safely (never dereference a pointer after `free`).
   - Sets `*head_ref = NULL;` before returning so the caller's head pointer cannot dangle.

## Input Format (`main`)

- First line: an integer `m` (`0 <= m <= 200`), the number of commands.
- Next `m` lines, each is one of:
  - `INS <id> <title> <pages>` — calls `head = insert_sorted(head, id, title, pages);` (prints nothing)
  - `DEL <id>` — calls `int ok = delete_by_id(&head, id);`:
    - if `ok == 1`, prints `DELETED <id>`
    - if `ok == 0`, prints `NOT FOUND <id>`
  - `PRT` — calls `print_list(head);`

Finally, call `free_list(&head);` before `main` returns `0`.

## Sample Input

```text
15
DEL 100
INS 20 Algorithms 450
INS 10 CPrimer 300
INS 30 Systems 520
INS 25 Networks 380
INS 20 Algorithms2 480
PRT
DEL 25
DEL 10
DEL 30
DEL 99
DEL 20
PRT
INS 15 Compilers 600
PRT
```

## Sample Output

```text
NOT FOUND 100
10 CPrimer 300
20 Algorithms2 480
25 Networks 380
30 Systems 520
DELETED 25
DELETED 10
DELETED 30
NOT FOUND 99
DELETED 20
EMPTY
15 Compilers 600
```

## Diagnostic Checkpoints

1. **Before coding**:
   - Distinguish the two head-update patterns (`BookNode *` return vs `BookNode **` double pointer) and explain why `delete_by_id` uses `BookNode **`.
   - Trace pointer rewiring for: (a) inserting into empty list / before head vs middle/tail; (b) deleting the head node vs deleting a non-head node (middle/tail), and freeing in the right order.
2. **Self-test & compilation hygiene**:
   - Compile with `clang -std=c99 -Wall -Wextra -Werror -fsanitize=address,undefined` **after every edit** before reporting.
   - Your own tests must cover: empty list delete & print, single-node delete then re-insert, duplicate `id` update (verify no duplicate node created), delete head / middle / tail / non-existent ID.
3. **Independent verification**: Tutor will independently test `insert_sorted`, `delete_by_id`, and `free_list` with `malloc`/`free` tracking to verify zero leaks, zero double-frees, surviving-node pointer preservation, `*head_ref == NULL` after `free_list(&head)`, and random stress operations.
