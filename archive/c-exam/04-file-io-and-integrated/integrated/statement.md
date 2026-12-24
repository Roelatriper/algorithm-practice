# Unit 4B: Course Score Ledger — Pure C Integrated Record Manager

## Background

A university department maintains a course score ledger stored in a plain text file. Each record has three fields, and dynamic records in memory are stored in a **singly linked list** kept sorted in **strictly ascending order of `id`**:

```c
typedef struct {
    int id;          /* integer student ID */
    char name[32];   /* single-word handle, no spaces, max 31 chars */
    int score;       /* integer score (may be negative, zero, or positive) */
} Record;

typedef struct Node {
    Record data;
    struct Node *next;
} Node;
```

### Text File Format

- **Line 1** (if the file is non-empty): the **course title**, a single line of text that **may contain spaces** (up to 63 characters, e.g., `CS101 Final Roster`).
- **Remaining lines** (0 or more): each valid record line contains `<id> <name> <score>` separated by spaces.
- Input files may be **completely empty** (`0` bytes), contain **blank lines**, **malformed lines**, or **duplicate `id`s**, use either Unix (`\n`) or Windows (`\r\n`) line endings, or **omit the trailing newline** on the last line.

Write a **pure ISO C99** program (`attempts/attempt-YYYY-MM-DD-HHMM.c`) that loads a score ledger from an input file into a sorted singly linked list, executes interactive insert/delete/find/list/rank commands, sorts the final records with a **hand-written $O(n \log n)$ sort**, saves the ranked ledger to an output file, and frees all allocated memory before exiting.

### Restrictions

- Pure ISO C99 only (`clang -std=c99 -Wall -Wextra -Werror -pedantic -Wvla`).
- Do **not** use `qsort` (or any library sort), non-standard extensions (`getline`, `strdup`, `gets`), C++ features, or VLAs.
- Do **not** use `while (!feof(fp))` as a file reading loop condition.
- Always check `fopen` and `malloc` for `NULL`, always `fclose` every opened `FILE *` and `free` every allocated block on **every** exit path (including error exits), and never call `fclose(NULL)`.

## Required Function Prototypes

You must implement and use the following exact C99 function prototypes (do **not** change parameter types or return types; an automated test harness will call each function independently and track memory and file handles):

```c
void strip_newline(char *s);
Node *insert_sorted(Node *head, Record rec);
Node *find_by_id(Node *head, int target_id);
int delete_by_id(Node **head_ref, int target_id);
void free_list(Node **head_ref);
int load_list_from_file(const char *path, char *title, int title_size,
                        Node **head_ref);
void sort_records(Record *arr, int n);
int save_records_to_file(const char *path, const char *title,
                         const Record *arr, int n);
```

*(You may define any `static` helper functions you need, such as `cmp_record`, `swap_records`, `partition_range`, `merge_ranges`, or `count_list`.)*

### Function Specifications

1. **`strip_newline(char *s)`**
   - If `s == NULL`, safely do nothing.
   - Removes all trailing `'\n'` and `'\r'` characters from the end of `s` in place (replacing them with `'\0'`).
   - Must safely handle `""` (empty string — never read `s[-1]`), strings with no trailing newline, Unix `"\n"`, and Windows `"\r\n"`.

2. **`insert_sorted(Node *head, Record rec)`** *(Style 1: return updated head pointer)*
   - Maintains the list in strictly ascending order of `data.id`.
   - If a node with `p->data.id == rec.id` **already exists**, updates `p->data = rec;` **in place** (0 extra `malloc`) and returns `head`.
   - Otherwise, dynamically allocates one `Node` with `malloc(sizeof(Node))` (if `malloc` returns `NULL`, leaves the existing list intact and returns `head`), initializes `data` and `next`, inserts it at the proper position (empty list, before head, middle, or tail), and returns the (possibly updated) head pointer.
   - Do **not** print inside `insert_sorted`.

3. **`find_by_id(Node *head, int target_id)`**
   - Traverses `head` looking for `p->data.id == target_id`.
   - Returns the **original node pointer** if found, or `NULL` if not found (including when `head == NULL`).
   - Do **not** print inside `find_by_id`.

4. **`delete_by_id(Node **head_ref, int target_id)`** *(Style 2: double pointer)*
   - If `head_ref == NULL` or `*head_ref == NULL`, returns `0` (check `head_ref == NULL` **before** dereferencing `*head_ref`).
   - Unlinks and `free`s the node with `data.id == target_id` (updating `*head_ref` when deleting the head) and returns `1`.
   - If not found, leaves the list unchanged and returns `0`.
   - Do **not** print inside `delete_by_id`.

5. **`free_list(Node **head_ref)`** *(Style 2: double pointer)*
   - If `head_ref == NULL`, safely does nothing.
   - Frees every node in `*head_ref` safely without use-after-free, and sets `*head_ref = NULL;`.

6. **`load_list_from_file(const char *path, char *title, int title_size, Node **head_ref)`**
   - **Defensive guard**: If `path == NULL || title == NULL || title_size <= 0 || head_ref == NULL`, return `-1`.
   - Opens `path` in `"r"` mode with `fopen`. If `fopen` returns `NULL`, return `-1` without modifying `*head_ref` or `title`.
   - Frees any existing nodes in `*head_ref` (`free_list(head_ref)`) and sets `title[0] = '\0'`.
   - Reads Line 1 with `fgets(title, title_size, fp)`:
     - If `fgets` returns `NULL` (empty file), closes `fp` and returns `0`.
     - Otherwise, calls `strip_newline(title)`.
   - Reads remaining lines in a `while (fgets(line, (int)sizeof(line), fp) != NULL)` loop:
     - Parses each line with `sscanf(line, "%d %31s %d", &rec.id, rec.name, &rec.score)`.
     - If `sscanf` returns `3`, calls `*head_ref = insert_sorted(*head_ref, rec);`.
     - Otherwise skips blank or malformed lines.
     - Note: if multiple valid lines share the same `id`, `insert_sorted` updates that node in place (later line wins).
   - Closes `fp` with `fclose(fp)` and returns the **final number of nodes in `*head_ref`** (`>= 0`).
   - Do **not** print inside `load_list_from_file`.

7. **`sort_records(Record *arr, int n)`**
   - **Defensive guard**: If `arr == NULL || n <= 1`, safely return without allocating memory.
   - Sorts `arr[0 .. n - 1]` in place using a **hand-written $O(n \log n)$ algorithm** (your choice of **Merge Sort** with one top-level `malloc`/`free` buffer OR **Hoare Quick Sort** with value-copied mid pivot and 0 `malloc`; `qsort` is forbidden):
     1. Primary key: `score` **descending** (higher score first);
     2. Secondary key (tie-breaker): `id` **ascending** (smaller ID first).
   - Your comparator must **not** overflow on `INT_MIN` / `INT_MAX` (use `<` / `>`, never subtraction).
   - Must handle sorted, reverse-sorted, and all-equal inputs of size `n = 50000` cleanly without stack overflow or $O(n^2)$ blowup.

8. **`save_records_to_file(const char *path, const char *title, const Record *arr, int n)`**
   - **Defensive guard**: If `path == NULL || title == NULL || n < 0 || (n > 0 && arr == NULL)`, return `-1`.
   - Opens `path` in `"w"` mode with `fopen`. If `fopen` returns `NULL`, return `-1`.
   - Writes `title` followed by `'\n'`.
   - If `n > 0`, traverses `arr[0 .. n - 1]` using a `const Record *` pointer (`p`, `end`) and writes `<id> <name> <score>\n` per record (when `n == 0 && arr == NULL`, do **not** compute `arr + n`).
   - Checks both `fprintf(...) < 0` and `fclose(fp) != 0`; always closes `fp` on every exit path. Returns `0` on success, `-1` on write or close error.
   - Do **not** print to `stdout` inside `save_records_to_file`.

## Program Behavior (`main`)

1. Read `<in_path> <out_path>` from `stdin` using `scanf("%255s %255s", in_path, out_path)`.
   - If `scanf` does **not** return `2`, print `INVALID INPUT` and return `0`.
2. Declare `char title[64]; Node *head = NULL;` and call `load_list_from_file(in_path, title, (int)sizeof(title), &head)`.
   - If it returns `< 0`, print `OPEN ERROR` and return `0`.
   - Otherwise print:
     ```text
     TITLE <title>
     LOADED <loaded>
     ```
3. Read `m` (`0 <= m <= 500`) from `stdin` using `scanf("%d", &m)`.
   - If `scanf != 1 || m < 0`, print `INVALID INPUT`, call `free_list(&head);`, and return `0`.
4. Process the next `m` commands (each starts with a single uppercase keyword):
   - `INS <id> <name> <score>` — inserts/updates via `head = insert_sorted(head, rec);` (prints nothing).
   - `DEL <id>` — calls `delete_by_id(&head, id)`:
     - if `1`, prints `DELETED <id>`;
     - if `0`, prints `NOT FOUND <id>`.
   - `FIND <id>` — calls `find_by_id(head, id)`:
     - if non-`NULL`, prints `FOUND <id> <name> <score>`;
     - if `NULL`, prints `NOT FOUND <id>`.
   - `LIST` — prints the linked list in ascending `id` order: `EMPTY` if `head == NULL`, else one `<id> <name> <score>` per line.
   - `RANK` — exports the current list into a temporary `malloc`'d `Record` array (`EMPTY` if `n == 0`), sorts it with `sort_records(arr, n)`, prints one `<id> <name> <score>` per line using a `const Record *` pointer loop, and `free`s the temporary array (**must not modify the linked list `head`**).
5. After all `m` commands complete, export the final linked list (count `n`) into a `Record` array (if `n > 0`, `malloc` + copy + `sort_records`; if `n == 0`, keep `arr = NULL`), call `save_records_to_file(out_path, title, arr, n)`, then **free `arr` and call `free_list(&head);`**.
   - If `save_records_to_file` returns `!= 0`, print `SAVE ERROR` and return `0`.
   - Otherwise print `SAVED <n>` and return `0`.

## Sample Input File (`tests/sample_in.txt`)

*(Note: Line 3 is blank, Line 5 is malformed, `102` appears twice, and Line 8 intentionally has **no** trailing `\n`!)*

```text
CS101 Final Roster
103 Carol 85

101 Alice 92
malformed row
102 Bob 70
102 Bob 85
104 Dave 60
```

### Sample `stdin`

```text
c-exam/04-file-io-and-integrated/integrated/tests/sample_in.txt .build/integrated_out.txt
10
LIST
FIND 102
FIND 999
INS 105 Eve 92
INS 104 Dave 85
DEL 101
DEL 999
RANK
LIST
DEL 103
```

### Sample `stdout`

```text
TITLE CS101 Final Roster
LOADED 4
101 Alice 92
102 Bob 85
103 Carol 85
104 Dave 60
FOUND 102 Bob 85
NOT FOUND 999
DELETED 101
NOT FOUND 999
105 Eve 92
102 Bob 85
103 Carol 85
104 Dave 85
102 Bob 85
103 Carol 85
104 Dave 85
105 Eve 92
DELETED 103
SAVED 3
```

### Sample Output File (`.build/integrated_out.txt`)

```text
CS101 Final Roster
105 Eve 92
102 Bob 85
104 Dave 85
```

## Diagnostic Checkpoints

1. **Before coding**:
   - In `load_list_from_file`, if `fopen` fails when `*head_ref` already holds nodes, why shouldn't we call `free_list(head_ref)` before `fopen`? And if `main` fails when reading `m` (after `load_list_from_file` succeeded) or fails on `save_records_to_file`, what happens if we `return 0` directly without cleanup?
   - In `RANK`, why do we export the linked list to a temporary `Record` array instead of sorting the linked list in place? What invariant must hold on `head` immediately after `RANK` finishes?
   - Which hand-written $O(n \log n)$ algorithm (Merge Sort or Hoare Quick Sort) will you write inside `sort_records`, and what are the 2 key bugs you must watch out for in your chosen algorithm?
2. **Self-test & compilation hygiene**:
   - Compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic -Wvla -fsanitize=address,undefined` **after every edit** before reporting (always double-check the compiled `.c` filename!).
   - Your own tests must cover:
     1. Official sample + verifying `.build/integrated_out.txt` content AND feeding it back as input (`m = 0`) for a round-trip check;
     2. Completely empty input file (`0` bytes) with `LIST`, `RANK`, `DEL`, `INS`, and saving;
     3. Deleting every node until the list becomes empty (`LIST` / `RANK` print `EMPTY`, `SAVED 0` writes empty-record file without UBSan);
     4. Missing input file (`OPEN ERROR`), invalid `stdin` (`INVALID INPUT`), and unwritable output path (`SAVE ERROR`).
3. **Independent verification**: Tutor will independently test all 8 functions in isolation with `malloc`/`free` and `fopen`/`fclose` tracking (OOM, `NULL` guards, surviving node pointers, zero leaks on every error path, `n = 50000` sorted/reverse/all-equal/random sort check with `INT_MIN`/`INT_MAX` comparator check, `n == 0 && arr == NULL` save check, round-trip reload) plus end-to-end CLI verification.
