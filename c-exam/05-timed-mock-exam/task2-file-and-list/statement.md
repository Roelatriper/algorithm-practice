# Mock Task 2: Campus Weather Stations — File I/O & Sorted Singly Linked List Manager

## Background

Using the same campus weather station fields as Task 1, store active station records in a dynamically allocated **singly linked list** maintained in **strictly ascending order of `id`**:

```c
typedef struct {
    int id;          /* integer station ID */
    char zone[32];   /* single-word zone name, no spaces, max 31 chars */
    int temp;        /* temperature in tenths of C (may be negative, zero, or positive) */
} Station;

typedef struct StationNode {
    Station data;
    struct StationNode *next;
} StationNode;
```

### Text File Format

- **Line 1** (if the file is non-empty): a **report header**, a single line of text that **may contain spaces** (up to 63 characters, e.g., `Winter Campus Weather Log`).
- **Remaining lines** (0 or more): each valid record line contains `<id> <zone> <temp>` separated by spaces.
- Input files may be **completely empty** (`0` bytes), contain **blank lines**, **malformed lines**, or **duplicate `id`s**, use Unix (`\n`) or Windows (`\r\n`) line endings, or **omit the trailing newline** on the last line.

Write a **pure ISO C99** program (`attempts/attempt-YYYY-MM-DD-HHMM.c`) that collects character/line statistics on an input file, loads its header and station records into a sorted singly linked list, executes interactive `INS` / `DEL` / `FIND` / `LIST` commands, saves the resulting list to an output file, and frees all allocated memory and file handles on every exit path.

## Restrictions

- Pure ISO C99 only (`clang -std=c99 -Wall -Wextra -Werror -pedantic -Wvla`).
- Do **not** use non-standard extensions (`getline`, `strdup`, `gets`), C++ features, or VLAs.
- Do **not** use `while (!feof(fp))` as a file reading loop condition.
- Every opened `FILE *` must be closed and every allocated node must be freed on **every** exit path; never call `fclose(NULL)`.

## Required Function Prototypes

Implement and use these exact C99 function prototypes (do **not** change parameter types or return types; an automated test harness calls each function independently and tracks heap allocations and file handles):

```c
void strip_newline(char *s);
int count_file_stats(const char *path, int *out_chars, int *out_lines);
StationNode *insert_sorted(StationNode *head, Station st);
StationNode *find_by_id(StationNode *head, int target_id);
int delete_by_id(StationNode **head_ref, int target_id);
void free_list(StationNode **head_ref);
int load_stations_from_file(const char *path, char *header, int header_size,
                            StationNode **head_ref);
int save_list_to_file(const char *path, const char *header,
                      const StationNode *head);
```

### Function Specifications

1. **`strip_newline(char *s)`**

   - If `s == NULL`, safely do nothing.
   - Removes all trailing `'\n'` and `'\r'` characters from the end of `s` in place.
   - Must safely handle empty strings `""`, strings without trailing newlines, Unix `"\n"`, and Windows `"\r\n"`.
2. **`count_file_stats(const char *path, int *out_chars, int *out_lines)`**

   - If `path == NULL || out_chars == NULL || out_lines == NULL`, return `-1`.
   - Opens `path` in `"r"` mode with `fopen`. If `fopen` returns `NULL`, return `-1`.
   - Reads the file character by character using `fgetc`:
     - `*out_chars`: total characters read before `EOF`.
     - `*out_lines`: `0` for an empty file; otherwise each `'\n'` finishes a line, and if the final character before `EOF` is not `'\n'`, that final unterminated line counts as 1 additional line.
   - Closes `fp` and returns `0`. Do **not** print inside this function.
3. **`insert_sorted(StationNode *head, Station st)`** *(return updated head pointer)*

   - Keeps the list in strictly ascending order of `data.id`.
   - If a node with `p->data.id == st.id` already exists, updates `p->data = st;` **in place** (`0` extra `malloc`) and returns `head`.
   - Otherwise allocates one `StationNode` with `malloc` (on `NULL`, leaves existing list intact and returns `head`), inserts it at the proper position (empty list, head, middle, or tail), and returns the updated head pointer.
   - Do **not** print inside `insert_sorted`.
4. **`find_by_id(StationNode *head, int target_id)`**

   - Searches `head` for `p->data.id == target_id`.
   - Returns the **exact original node pointer** on hit, or `NULL` on miss (including `head == NULL`).
   - Do **not** print inside `find_by_id`.
5. **`delete_by_id(StationNode **head_ref, int target_id)`** *(double pointer)*

   - If `head_ref == NULL` or `*head_ref == NULL`, return `0`.
   - Unlinks and `free`s the node with `data.id == target_id` (updating `*head_ref` when deleting the head) and returns `1`.
   - If not found, leaves the list unchanged and returns `0`.
   - Do **not** print inside `delete_by_id`.
6. **`free_list(StationNode **head_ref)`** *(double pointer)*

   - If `head_ref == NULL`, safely do nothing.
   - Frees every node in `*head_ref` safely and sets `*head_ref = NULL;`.
7. **`load_stations_from_file(const char *path, char *header, int header_size, StationNode **head_ref)`**

   - If `path == NULL || header == NULL || header_size <= 0 || head_ref == NULL`, return `-1`.
   - Opens `path` in `"r"` mode. If `fopen` returns `NULL`, return `-1` **without** modifying `*head_ref` or `header`.
   - Frees any existing nodes in `*head_ref` (`free_list(head_ref)`) and sets `header[0] = '\0'`.
   - Reads Line 1 with `fgets(header, header_size, fp)`:
     - If `fgets` returns `NULL` (empty file), closes `fp` and returns `0`.
     - Otherwise strips trailing newline characters via `strip_newline(header)`.
   - Reads remaining lines with `fgets`:
     - Parses `<id> <zone> <temp>` with `sscanf(line, "%d %31s %d", ...)`.
     - If `sscanf` returns `3`, inserts/updates via `*head_ref = insert_sorted(*head_ref, st);`.
     - Otherwise skips blank or malformed lines.
   - Closes `fp` and returns the **final number of nodes** in `*head_ref` (`>= 0`).
   - Do **not** print inside `load_stations_from_file`.
8. **`save_list_to_file(const char *path, const char *header, const StationNode *head)`**

   - If `path == NULL || header == NULL`, return `-1`.
   - Opens `path` in `"w"` mode. If `fopen` returns `NULL`, return `-1`.
   - Writes `<header>\n`, then traverses `head` (if non-`NULL`) and writes `<id> <zone> <temp>\n` for each node. An empty list (`head == NULL`) is valid and writes only `<header>\n`.
   - Checks write errors (`fprintf < 0`) and `fclose(fp) != 0`, always closing `fp` on every exit path.
   - Returns the **number of station records written (`>= 0`)** on success, or **`-1`** on error.
   - Do **not** print to `stdout` inside `save_list_to_file`.

## Program Behavior (`main`)

1. Read `<in_path> <out_path>` from `stdin` via `scanf("%255s %255s", in_path, out_path)`.
   - If `scanf != 2`, print `INVALID INPUT` and return `0`.
2. Call `count_file_stats(in_path, &chars, &lines)`.
   - If it returns `!= 0`, print `OPEN ERROR` and return `0`.
3. Declare `char header[64]; StationNode *head = NULL;` and call `load_stations_from_file(in_path, header, (int)sizeof(header), &head)`.
   - If it returns `< 0`, print `OPEN ERROR` and return `0`.
4. Print:
   ```text
   STATS <chars> <lines>
   HEADER <header>
   LOADED <loaded>
   ```
5. Read `m` (`0 <= m <= 500`) via `scanf("%d", &m)`.
   - If `scanf != 1 || m < 0`, call `free_list(&head);`, print `INVALID INPUT`, and return `0`.
6. Process `m` commands:
   - `INS <id> <zone> <temp>` — calls `head = insert_sorted(head, st);` (prints nothing).
   - `DEL <id>` — calls `delete_by_id(&head, id)`: prints `DELETED <id>` if `1`, else `NOT FOUND <id>`.
   - `FIND <id>` — calls `find_by_id(head, id)`: prints `FOUND <id> <zone> <temp>` if non-`NULL`, else `NOT FOUND <id>`.
   - `LIST` — prints `EMPTY` if `head == NULL`, else one `<id> <zone> <temp>` per line in ascending `id` order.
   - If reading a command or its arguments fails (or an unknown command appears), call `free_list(&head);`, print `INVALID INPUT`, and return `0`.
7. Call `int saved = save_list_to_file(out_path, header, head);` and then `free_list(&head);`.
   - If `saved < 0`, print `SAVE ERROR` and return `0`.
   - Otherwise print `SAVED <saved>` and return `0`.

## Sample Input File (`tests/sample_in.txt`)

*(Line 3 is blank, Line 5 is malformed, `202` appears twice, and Line 8 has no trailing `\n`.)*

```text
Winter Campus Weather Log
203 North -15

201 East 40
bad entry here
202 South 120
202 South 135
204 West -50
```

### Sample `stdin`

```text
c-exam/05-timed-mock-exam/task2-file-and-list/tests/sample_in.txt .build/mock_t2_out.txt
9
LIST
FIND 202
FIND 999
INS 205 North 10
INS 204 West -25
DEL 201
DEL 999
LIST
DEL 203
```

### Sample `stdout`

```text
STATS 108 8
HEADER Winter Campus Weather Log
LOADED 4
201 East 40
202 South 135
203 North -15
204 West -50
FOUND 202 South 135
NOT FOUND 999
DELETED 201
NOT FOUND 999
202 South 135
203 North -15
204 West -25
205 North 10
DELETED 203
SAVED 3
```

### Sample Output File (`.build/mock_t2_out.txt`)

```text
Winter Campus Weather Log
202 South 135
204 West -25
205 North 10
```
