# Unit 4A: Course Gradebook — Pure C File I/O & Line Processing

## Background

A university course stores its gradebook in a plain text file. Each student record has three fields:

```c
typedef struct {
    int id;          /* integer student ID */
    char name[32];   /* single-word student handle, no spaces, max 31 chars */
    int score;       /* integer score (may be negative, zero, or positive) */
} Student;
```

### Text File Format

- **Line 1** (if the file is non-empty): the **course title**, a single line of text that **may contain spaces** (up to 63 characters, e.g., `C Programming 2026`).
- **Remaining lines** (0 or more): each valid student line contains `<id> <name> <score>` separated by spaces.
- Input files may be **completely empty** (`0` bytes), contain **blank lines** or malformed lines, use either Unix (`\n`) or Windows (`\r\n`) line endings, or **omit the trailing newline** on the last line.

Write a **pure ISO C99** program (`attempts/attempt-YYYY-MM-DD-HHMM.c`) that analyzes an input file, loads the title and student records, filters students with `score >= min_score` (preserving original order), and saves the filtered gradebook to an output file.

### Restrictions

- Pure ISO C99 only (`clang -std=c99 -Wall -Wextra -Werror -pedantic -Wvla`).
- Do **not** use non-standard extensions (`getline`, `strdup`, `gets`), C++ features, or VLAs.
- Do **not** use `while (!feof(fp))` as a file reading loop condition.
- Always check `fopen` for `NULL`, always `fclose` every opened `FILE *` on every exit path, and never call `fclose(NULL)`.
- When reading with `fgetc`, always store the return value in an **`int`** variable (not `char`) before comparing with `EOF`.

## Required Function Prototypes

You must implement and use the following exact C99 function prototypes (do **not** change parameter types or return types; an automated test harness will call each function independently):

```c
void strip_newline(char *s);
int analyze_text_file(const char *path, int *out_chars, int *out_lines);
int load_gradebook(const char *path, char *title, int title_size,
                   Student *arr, int max_n);
int save_gradebook(const char *path, const char *title,
                   const Student *arr, int n);
```

### Function Specifications

1. **`strip_newline(char *s)`**
   - If `s == NULL`, safely do nothing.
   - Removes all trailing `'\n'` and `'\r'` characters from the end of `s` in place (replacing them with `'\0'`).
   - Must safely handle `""` (empty string — never read `s[-1]`), strings with no trailing newline, Unix `"\n"`, and Windows `"\r\n"`.

2. **`analyze_text_file(const char *path, int *out_chars, int *out_lines)`**
   - **Defensive guard**: If `path == NULL || out_chars == NULL || out_lines == NULL`, return `-1`.
   - Opens `path` in `"r"` mode with `fopen`. If `fopen` returns `NULL`, return `-1` (do not call `fclose`).
   - Reads the file character by character using `int ch; while ((ch = fgetc(fp)) != EOF)`:
     - `*out_chars`: total number of characters read before `EOF`.
     - `*out_lines`: total number of lines:
       - If the file is empty (`*out_chars == 0`), `*out_lines = 0`.
       - Otherwise, each `'\n'` terminates a line; if the very last character before `EOF` is **not** `'\n'`, that final unterminated line also counts as 1 line.
   - Closes `fp` with `fclose(fp)` and returns `0`.
   - Do **not** print inside `analyze_text_file`.

3. **`load_gradebook(const char *path, char *title, int title_size, Student *arr, int max_n)`**
   - **Defensive guard**: If `path == NULL || title == NULL || title_size <= 0 || max_n < 0 || (max_n > 0 && arr == NULL)`, return `-1`.
   - Opens `path` in `"r"` mode with `fopen`. If `fopen` returns `NULL`, return `-1`.
   - Initializes `title[0] = '\0'`.
   - Reads Line 1 into `title` with `fgets(title, title_size, fp)`:
     - If `fgets` returns `NULL` (empty file), closes `fp` and returns `0` (`title` stays `""`).
     - Otherwise, calls `strip_newline(title)`.
   - Reads subsequent lines with `fgets` into a local buffer (e.g., `char line[256];`) while `count < max_n`:
     - Parses each line with `sscanf(line, "%d %31s %d", &id, name, &score)`.
     - If `sscanf` returns `3`, stores the record in `arr[count]` and increments `count`.
     - Otherwise (blank lines or malformed lines), skips the line and continues.
     - Note: if `max_n == 0`, Line 1 is still read into `title` (if present), 0 records are stored, `fp` is closed, and `0` is returned.
   - Closes `fp` with `fclose(fp)` and returns `count` (`0 <= count <= max_n`).
   - Do **not** print inside `load_gradebook`.

4. **`save_gradebook(const char *path, const char *title, const Student *arr, int n)`**
   - **Defensive guard**: If `path == NULL || title == NULL || n < 0 || (n > 0 && arr == NULL)`, return `-1`.
   - Opens `path` in `"w"` mode with `fopen`. If `fopen` returns `NULL`, return `-1`.
   - Writes `title` followed by `'\n'` (`fprintf(fp, "%s\n", title)`).
   - If `n > 0`, traverses `arr[0 .. n - 1]` using a `const Student *` pointer (`p`, `end`) and writes one record per line:
     ```text
     <id> <name> <score>
     ```
     (Be careful: when `arr == NULL && n == 0`, do **not** compute `arr + n`!)
   - Checks `fprintf` / `fclose` return values; always closes `fp` before returning (`0` on success, `-1` on write or close error).
   - Do **not** print to `stdout` inside `save_gradebook`.

## Program Behavior (`main`)

1. Read `<in_path> <out_path> <min_score>` from `stdin` using:
   ```c
   scanf("%255s %255s %d", in_path, out_path, &min_score)
   ```
   - If `scanf` does **not** return `3`, print `INVALID INPUT` (followed by `\n`) and return `0`.
2. Call `analyze_text_file(in_path, &chars, &lines)`.
   - If it returns `!= 0`, print `OPEN ERROR` and return `0`.
3. Call `load_gradebook(in_path, title, (int)sizeof(title), arr, 1000)` (where `char title[64];` and `arr` holds up to `1000` `Student` records).
   - If it returns `< 0`, print `OPEN ERROR` and return `0`.
4. Copy all students with `score >= min_score` into a second array `passed` (preserving original order), counting `pass_count`.
5. Call `save_gradebook(out_path, title, passed, pass_count)`.
   - If it returns `!= 0`, print `SAVE ERROR` and return `0`.
6. Otherwise, print exactly 4 lines to `stdout`:
   ```text
   STATS <chars> <lines>
   TITLE <title>
   LOADED <n>
   SAVED <pass_count>
   ```
7. Return `0`.

## Sample Input File (`tests/sample_in.txt`)

*(Note: Line 3 is blank, and Line 6 intentionally has **no** trailing `\n`!)*

```text
C Programming 2026
101 Alice 92

102 Bob 58
103 Carol 85
104 Dave 60
```

### Sample `stdin`

```text
c-exam/04-file-io-and-integrated/file-io/tests/sample_in.txt .build/sample_out.txt 60
```

### Sample `stdout`

```text
STATS 68 6
TITLE C Programming 2026
LOADED 4
SAVED 3
```

### Sample Output File (`.build/sample_out.txt`)

```text
C Programming 2026
101 Alice 92
103 Carol 85
104 Dave 60
```

## Diagnostic Checkpoints

1. **Before coding**:
   - Why is `while (!feof(fp)) { fscanf(fp, ...); ... }` buggy on both an empty file and a normal file? What is the right loop condition for `fscanf` and `fgets`?
   - Why must the return value of `fgetc(fp)` / `getchar()` be stored in `int` rather than `char` before comparing with `EOF`?
   - What is the difference between `fopen` and `freopen` (when should you use each), and what happens if `fopen` returns `NULL` and you still call `fclose(fp)`?
2. **Self-test & compilation hygiene**:
   - Compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic -Wvla -fsanitize=address,undefined` **after every edit** before reporting (always double-check the compiled `.c` filename!).
   - Your own tests must cover:
     1. Non-existent input file (`OPEN ERROR`),
     2. Completely empty input file (`STATS 0 0`, empty title, `LOADED 0`, `SAVED 0`),
     3. Last line with **no trailing newline** (verify no missed record and no duplicated record),
     4. Blank lines / Windows `\r\n` endings / title with spaces,
     5. Invalid `stdin` input (`INVALID INPUT`) and unwritable output path (`SAVE ERROR`),
     6. Round-trip check: loading the saved output file back gives the exact same title and filtered records.
3. **Independent verification**: Tutor will independently test `strip_newline` (`NULL`, `""`, `\r\n`, no newline), `analyze_text_file` (empty file, no trailing `\n`, non-existent file, byte `0xFF` trap catching `char` vs `int`), `load_gradebook` (empty file, title-only, blank/malformed lines, `max_n == 0` / truncation, `NULL` guards), `save_gradebook` (`n == 0` with `arr == NULL` UBSan check, unwritable path, round-trip reload), and `main` end-to-end.
