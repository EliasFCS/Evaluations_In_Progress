<p align="center">
  <img src="./Readme_assets/Banner.svg" alt="Banner" width="100%" height="auto" />
</p>

<br />

<div align="center">
  <a href="https://koor.fr/C/Tutorial/Index.wp" target="_blank" rel="noopener">
    <img src="./Readme_assets/CBadge.svg" alt="Language C Badge" width="250" height="49" />
  </a>
</div>

<br />
<br />
<br />
<br />

<div align="center">

# Readline

<br />

<img src="./Readme_assets/ReadmeRessource.svg" alt="My Readline Stream Illustration" width="200" align="center" />

<br />

*"Buffered line reading from any POSIX file descriptor"*

</div>

<br />
<br />

<div align="center">

## {🗂️}\ Summary

<br />

<h3>
  <a href="#context" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Context</kbd>
  </a>
</h3>

<br />

<h3>
  <a href="#guide" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Guide</kbd>
  </a>
</h3>

<br />

<h3>
  <a href="#more-information" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">More Information</kbd>
  </a>
</h3>

<br />

<h3>
  <a href="#download" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Download</kbd>
  </a>
</h3>

<br />

<h3>
  <a href="#future" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Future</kbd>
  </a>
</h3>

<br />

<h3>
  <a href="#credits" style="text-decoration: none;">
    <kbd style="font-size: 0.9em; padding: 0.3em 0.6em; font-weight: bold;">Credits</kbd>
  </a>
</h3>

<br />
<br />

> Clickable Buttons!

</div>

<br />
<br />

<div align="center">

<h2 id="context">{📚}\ Context</h2>

</div>

<br />

> ---
>
> In high-level languages like Python, reading a file line by line is as simple as `for line in file:`. In C, however, low-level I/O works with raw bytes through the `read()` system call rather than ready-made line iterators.
>
> **My Readline** recreates buffered line reading from scratch in **C**, exposing two functions:
>
> * **`char *my_readline(int fd)`**: Reads one line at a time from any file descriptor (`fd`)—including regular files, standard input (`stdin`), pipes, and shell redirections—and returns it as a newly allocated string without the trailing `'\n'`. Returns `NULL` on end-of-file (EOF) or error.
> * **`void init_my_readline(void)`**: Clears and frees the internal leftover storage so you can safely switch to reading another file or stream.
>
> On each call, `my_readline()` reads chunks of **`READLINE_READ_SIZE`** bytes, preserves any characters read past `'\n'` in a global storage pointer (`readline_storage`), and manages heap memory cleanly while respecting strict project constraints:
>
> * Compiled with **`-Wall -Wextra -Werror`**.
> * Maximum of **two global variables** (`READLINE_READ_SIZE` and `readline_storage`).
> * **No `static` variables**, **no multiline or logic macros**, and **only `malloc`, `free`, `read`, `open`, and `close`** allowed.
>
> ---

<br />

<div align="center">

<img src="./Readme_assets/ReadmeRessource1.jpg" alt="C Language Logo" width="200" align="center" />

<br />

*"C Language Logo"*

<br />
<br />

<h2 id="guide">{📖}\ Guide</h2>

</div>

<br />

> <a href="https://koor.fr/C/Tutorial/Index.wp" target="_blank" rel="noopener">
>   <img src="./Readme_assets/CBadge.svg" alt="C Language Badge" width="250" height="50" />
> </a>
>
> <br />
>
> ### `my_readline.c`
>
> Rather than reading one byte at a time or relying on forbidden standard library helpers (`lseek`, `fread`, `fopen`, `strlen`, `memcpy`), `my_readline.c` breaks the task into four straightforward steps.
>
> <br />
>
> #### 1. Global Variables & String Helpers
>
> * **`extern int READLINE_READ_SIZE`**: Declared as `extern` so the test harness or caller program can define and change the chunk size (such as `1`, `512`, or `10000`) without linker conflicts.
> * **`char *readline_storage = NULL`**: Holds leftover bytes already read after a newline (`'\n'`) so the next `my_readline()` call can serve the next line without losing data.
> * **Minimal helpers**: `readline_strlen()`, `readline_copy_bytes()`, `readline_dup_range()`, and `readline_find_newline()` handle string length, byte copying, heap duplication, and newline scanning within a given range `[start, len)`.

```c
#include <stdlib.h>
#include <unistd.h>

extern int READLINE_READ_SIZE;

char *readline_storage = NULL;

size_t readline_strlen(const char *str)
{
    size_t len = 0;

    if (!str)
        return 0;
    while (str[len] != '\0')
        len++;
    return len;
}

void readline_copy_bytes(char *dst, const char *src, size_t count)
{
    size_t index = 0;

    while (index < count)
    {
        dst[index] = src[index];
        index++;
    }
}

char *readline_dup_range(const char *src, size_t len)
{
    char *copy = malloc(len + 1);

    if (!copy)
        return NULL;
    readline_copy_bytes(copy, src, len);
    copy[len] = '\0';
    return copy;
}

int readline_find_newline(const char *buf, size_t start, size_t len,
    size_t *index)
{
    while (start < len)
    {
        if (buf[start] == '\n')
        {
            *index = start;
            return 1;
        }
        start++;
    }
    return 0;
}
```

<br />
<br />

> #### 2. Growing the Line Buffer (`readline_append_chunk`)
>
> A single line can be much longer than `READLINE_READ_SIZE` (especially when `READLINE_READ_SIZE` is `1`).
>
> To keep reading fast and avoid reallocating on every chunk, **`readline_append_chunk()`** doubles the working buffer capacity starting from `64` bytes whenever more space is needed, checks for integer overflow before allocating, copies the existing bytes, frees the old buffer, and appends the new chunk.

```c
int readline_append_chunk(char **buf, size_t *len, size_t *cap,
    const char *chunk, size_t chunk_len)
{
    size_t max_size = (size_t)-1;
    size_t needed;
    size_t new_cap;
    char *new_buf;

    if (chunk_len > max_size - *len - 1)
        return 0;
    needed = *len + chunk_len + 1;
    if (needed > *cap)
    {
        new_cap = (*cap == 0) ? 64 : *cap;
        while (new_cap < needed)
        {
            if (new_cap > max_size / 2)
            {
                new_cap = needed;
                break;
            }
            new_cap *= 2;
        }
        new_buf = malloc(new_cap);
        if (!new_buf)
            return 0;
        if (*buf != NULL)
        {
            readline_copy_bytes(new_buf, *buf, *len);
            free(*buf);
        }
        *buf = new_buf;
        *cap = new_cap;
    }
    readline_copy_bytes(*buf + *len, chunk, chunk_len);
    *len += chunk_len;
    (*buf)[*len] = '\0';
    return 1;
}
```

<br />
<br />

> #### 3. Extracting a Line & Resetting State
>
> **`readline_extract_line()`** handles all three end-of-line outcomes cleanly and frees the temporary working buffer `buf`:
>
> * **Nothing read (`!buf || len == 0`)**: Returns `NULL` (such as on an empty file or after EOF).
> * **EOF without `'\n'` (`!has_newline`)**: Duplicates and returns the remaining text as the last line.
> * **Newline found (`has_newline`)**: Returns the line up to `'\n'` (returning `""` for an empty line) and saves any leftover bytes after `'\n'` in `readline_storage`.
>
> **`init_my_readline()`** frees `readline_storage` and resets it to `NULL` so switching between files leaves no stale data or memory leaks.

```c
char *readline_extract_line(char *buf, size_t len, int has_newline,
    size_t newline_index)
{
    char *line;
    size_t rem_len;

    if (!buf || len == 0)
    {
        free(buf);
        return NULL;
    }
    if (!has_newline)
    {
        line = readline_dup_range(buf, len);
        free(buf);
        return line;
    }
    line = readline_dup_range(buf, newline_index);
    if (!line)
    {
        free(buf);
        return NULL;
    }
    rem_len = len - newline_index - 1;
    if (rem_len > 0)
    {
        readline_storage = readline_dup_range(buf + newline_index + 1, rem_len);
        if (!readline_storage)
        {
            free(line);
            free(buf);
            return NULL;
        }
    }
    free(buf);
    return line;
}

void init_my_readline(void)
{
    free(readline_storage);
    readline_storage = NULL;
}
```

<br />
<br />

> #### 4. Core Line Reader (`my_readline`)
>
> **`my_readline(int fd)`** ties everything together in a clear sequence:
>
> 1. Reject invalid arguments (`fd < 0` or `READLINE_READ_SIZE <= 0`) by returning `NULL`.
> 2. Take ownership of `readline_storage` and check if a complete line (`'\n'`) is already stored—if so, extract and return it right away without calling `read()`.
> 3. Otherwise, allocate a temporary `read_buffer` of `READLINE_READ_SIZE` bytes and read chunks until a `'\n'` is found, `read()` returns `0` (EOF), or `read()` fails (`< 0`).
> 4. Free `read_buffer` (and `buf` on error) and return the extracted line.

```c
char *my_readline(int fd)
{
    char *buf;
    char *read_buffer;
    size_t len;
    size_t cap;
    size_t newline_index = 0;
    ssize_t bytes_read;
    int has_newline;

    if (fd < 0 || READLINE_READ_SIZE <= 0)
        return NULL;
    buf = readline_storage;
    readline_storage = NULL;
    len = readline_strlen(buf);
    has_newline = readline_find_newline(buf, 0, len, &newline_index);
    if (has_newline)
        return readline_extract_line(buf, len, 1, newline_index);
    read_buffer = malloc((size_t)READLINE_READ_SIZE);
    if (!read_buffer)
    {
        free(buf);
        return NULL;
    }
    cap = (buf != NULL) ? len + 1 : 0;
    while (!has_newline)
    {
        bytes_read = read(fd, read_buffer, (unsigned int)READLINE_READ_SIZE);
        if (bytes_read < 0)
        {
            free(read_buffer);
            free(buf);
            return NULL;
        }
        if (bytes_read == 0)
            break;
        if (!readline_append_chunk(&buf, &len, &cap, read_buffer,
                (size_t)bytes_read))
        {
            free(read_buffer);
            free(buf);
            return NULL;
        }
        has_newline = readline_find_newline(buf, len - (size_t)bytes_read, len,
            &newline_index);
    }
    free(read_buffer);
    return readline_extract_line(buf, len, has_newline, newline_index);
}
```

<br />
<br />

> [!NOTE]
> ### How to use `my_readline()`
>
> Because `my_readline.c` is a library submission file, it intentionally does not contain a `main()` function and declares `extern int READLINE_READ_SIZE;`.
>
> To use it in your own program, define `READLINE_READ_SIZE`, loop until `my_readline()` returns `NULL`, and `free()` each returned line:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int READLINE_READ_SIZE = 512;

char *my_readline(int fd);
void init_my_readline(void);

int main(void)
{
    char *str = NULL;
    int fd = open("./file.txt", O_RDONLY);

    while ((str = my_readline(fd)) != NULL)
    {
        printf("%s\n", str);
        free(str);
    }
    close(fd);
    init_my_readline();
    return 0;
}
```

<br />
<br />
<br />

<div align="center">

<h2 id="more-information">{🗞️}\ More Information</h2>

<em>Technical overview of the API, project rules, and edge-case behavior.</em>

<br />

</div>

> ---
>
> #### 1. Public API & Global State
>
> | Symbol | Type / Signature | Role |
> |:---|:---|:---|
> | **`my_readline`** | `char *my_readline(int fd)` | Reads and returns the next line from `fd` (heap-allocated, without `'\n'`), or `NULL` on EOF/error. |
> | **`init_my_readline`** | `void init_my_readline(void)` | Frees `readline_storage` and resets it to `NULL` before reading a new file or stream. |
> | **`READLINE_READ_SIZE`** | `extern int` | Number of bytes requested per `read()` call (defined by the caller). |
> | **`readline_storage`** | `char *` | Global buffer storing unread remainder bytes after a newline between calls. |
>
> <br />
>
> #### 2. Project Constraints & Allowed Functions
>
> | Category | Rule |
> |:---|:---|
> | **Allowed Functions** | `malloc`, `free`, `read`, `open`, `close` |
> | **Forbidden Functions** | `lseek`, `fread`, `fopen`, and any other standard library or system calls inside `my_readline.c` |
> | **Variables & Macros** | Maximum 2 global variables; **no `static` variables**; no multiline macros or macros with logic; no `#include` of `.c` files |
> | **Compiler Flags** | Must compile cleanly with `-Wall -Wextra -Werror` |
>
> <br />
>
> #### 3. Tested Scenarios & Edge Cases
>
> | Scenario | Expected Behavior |
> |:---|:---|
> | `"one\ntwo\nthree\n"` | Returns `"one"`, `"two"`, `"three"`, then `NULL` (no `'\n'` included). |
> | `"one\ntwo"` (no trailing `'\n'`) | Returns `"one"`, `"two"`, then `NULL` (remaining storage is flushed at EOF). |
> | Empty file | Returns `NULL` on the very first call. |
> | `"a\n\nb\n"` (empty line) | Returns `"a"`, `""` (empty string, not `NULL`), `"b"`, then `NULL`. |
> | `READLINE_READ_SIZE = 1` | Produces the exact same lines as `512`. |
> | `READLINE_READ_SIZE = 10000` | Still returns one line per call and keeps the surplus in `readline_storage`. |
> | Line longer than `READLINE_READ_SIZE` | Grows the buffer dynamically and returns the full line in one string. |
> | Standard input / pipe (`fd = 0`) | Reads lines from `stdin` (e.g., `echo "hello" \| ./my_readline` -> `"hello"`). |
> | Switching files with `init_my_readline()` | Discards leftovers from file A cleanly before reading file B with zero leaks. |
> | Invalid `fd` (e.g., `my_readline(-1)`) | Returns `NULL` safely without crashing. |
> | Memory check (`-g3 -fsanitize=address`) | Zero memory leaks and zero invalid memory accesses. |
>
> ---

<br />
<br />

> [!WARNING]
> **Compilation & Memory Checking**:
>
> Compile `my_readline.c` together with a caller file (for example `main.c`) that defines `int READLINE_READ_SIZE = 512;`:
>
> ```bash
> gcc -Wall -Wextra -Werror main.c my_readline.c -o my_readline
> ```
>
> On Linux / POSIX (or WSL), verify zero memory leaks with AddressSanitizer:
>
> ```bash
> gcc -Wall -Wextra -Werror -g3 -fsanitize=address main.c my_readline.c -o my_readline
> ```
>
> To remove the compiled binary:
>
> ```bash
> rm my_readline
> ```

<br />
<br />

<div align="center">

<h2 id="download">{📥}\ Download</h2>

</div>

<br />

> ---
>
> #### Prerequisites
>
> Make sure you have a C compiler installed on your system:
>
> <br />
>
> <a href="https://code.visualstudio.com/docs/cpp/config-mingw" target="_blank" rel="noopener">
>   <img src="./Readme_assets/GccBadge.svg" alt="GCC Badge" width="80" height="50" />
> </a>
>
> <br />
> <br />
>
> #### Quick Start:
>
> Create a test `main.c` file in the project root that supports both a file path argument and piped `stdin`:
>
> ```c
> #include <fcntl.h>
> #include <stdio.h>
> #include <stdlib.h>
> #include <unistd.h>
>
> int READLINE_READ_SIZE = 512;
>
> char *my_readline(int fd);
> void init_my_readline(void);
>
> int main(int ac, char **av)
> {
>     char *str = NULL;
>     int fd = (ac > 1) ? open(av[1], O_RDONLY) : 0;
>
>     if (fd < 0)
>         return 1;
>     while ((str = my_readline(fd)) != NULL)
>     {
>         printf("%s\n", str);
>         free(str);
>     }
>     if (ac > 1)
>         close(fd);
>     init_my_readline();
>     return 0;
> }
> ```
>
> Compile the program:
>
> ```bash
> gcc -Wall -Wextra -Werror main.c my_readline.c -o my_readline
> ```
>
> Run it with a file or standard input redirection:
>
> ```bash
> ./my_readline file.txt
> echo "hello" | ./my_readline
> ```
>
> On Windows, run the generated `.exe`:
>
> ```bash
> ./my_readline.exe file.txt
> ```
>
> The project can also be downloaded directly from GitHub.
>
> ---

<br />
<br />
<br />

| File | Description |
|:---:|:---|
| **my_readline.c** | Core implementation of `my_readline(int fd)`, `init_my_readline(void)`, and internal buffer helpers. |
| **README.md** | Project documentation, usage guide, and technical reference. |

<br />
<br />

```text
{🗂️}: My_Readline/
|
├── [📁]Readme_assets/
│   └── *All the assets of the "[📖]/README.md"*
|
├── [📄]/my_readline.c
└── [📖]/README.md
```

<br />
<br />

<div align="center">

```mermaid
flowchart TB

    Main[main.c] --> Executable((my_readline 'executable'))
    Readline[my_readline.c] --> Executable

    style Executable fill:#232323,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Main fill:#283593,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Readline fill:#283593,stroke:#F5F5F0,stroke-width:2px,color:#fff
```

*"Project Composition"*

</div>

<br />
<br />

<div align="center">

<h2 id="future">{🌌}\ Future</h2>

</div>

<br />

> ---
>
> **Beyond a Single Stream**
>
> While `my_readline` is designed around one global storage pointer per project rules, future extensions could include:
>
> * **Multi-Descriptor Support**: Track independent storage buffers per `fd` so callers can interleave reads across multiple open files without calling `init_my_readline()`.
> * **Custom Delimiters**: Provide a header (`my_readline.h`) and allow splitting streams on configurable delimiter characters beyond `'\n'`.
> * **Automated Test Suite**: Bundle a standalone regression harness covering varying `READLINE_READ_SIZE` values, pipes, and leak checks.
>
> ---

<br />
<br />

<div align="center">

<h2 id="credits">{📌}\ Credits</h2>

<br />

<a href="https://github.com/EliasFCS" target="_blank" rel="noopener">
  <img src="./Readme_assets/CreditBadge.svg" alt="EliasFCS Badge" width="450" height="54" />
</a>

</div>
