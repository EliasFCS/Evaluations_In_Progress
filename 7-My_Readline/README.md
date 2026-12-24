<p align="center">
<img src="./Readme_assets/Banner.svg" alt="Banner" width="800" height="200" />
</p>

<br />

<div align="center">

<a href="https://koor.fr/C/Tutorial/Index.wp" target="_blank" rel="noopener">
  <img src="./Readme_assets/CBadge.svg" alt="C Language Badge" width="250" height="49" />
</a>

</div>

<br />
<br />
<br />
<br />
<br />
<br />

<div align="center">

# My Readline

<br />

<img src="./Readme_assets/ReadmeRessource.svg" alt="My Readline Stream Illustration" width="200" align="center">

<br/>

*"A visual representation of buffered line reading from a file descriptor"*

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

> Clickable buttons!

</div>

<br />
<br />

<div align="center">

<h2 id="context">{📚}\ Context</h2>

</div>

<br />

> ---
>
> **My Readline** is a **low-level C library function** designed to **read** a **single line** at a time from any **POSIX file descriptor (`fd`)**, such as **regular files**, **standard input (`stdin`)**, or **shell redirections and pipes**.
>
> Unlike **high-level languages** that provide built-in **line iterators**, this project reconstructs **buffered line reading** from scratch using the **low-level `read()` system call** and **dynamic heap allocation (`malloc()` and `free()`)**.
>
> On each call, **`my_readline(int fd)`** pulls **chunks** of **`READLINE_READ_SIZE` bytes**, preserves any **unprocessed remainder** across calls in a **global storage pointer**, strips the **terminating newline (`'\n'`)**, and returns a **null-terminated heap string**—or **`NULL`** on **end-of-file** or **error**.
>
> ---

<br />

<div align="center">

<img src="./Readme_assets/ReadmeRessource1.jpg" alt="C Language Logo" width="200" align="center">

<br>

*"C Language Logo"*

<br />
<br />

<h2 id="guide">{📖}\ Guide</h2>

</div>

<br />

><a href="https://koor.fr/C/Tutorial/Index.wp" target="_blank" rel="noopener">
>  <img src="./Readme_assets/CBadge.svg" alt="C Language Badge" width="250" height="50" />
></a>
>
> <br />
>
> ### `my_readline.c`
>
> <br />
> <br />
>
> #### 1. Global State and Configuration
> <br>
>
> **`extern int READLINE_READ_SIZE`**:
>
> This **external global variable** controls the **exact number of bytes** requested per **`read()`** call. Because **test harnesses** and **caller programs** define and modify **`READLINE_READ_SIZE`** at **link time** or **runtime** (for example `1`, `512`, or `10000`), **`my_readline.c`** references it with **`extern`** so **no multiple-definition linker conflicts** occur.
>
> <br />
>
> **`char *readline_storage = NULL`**:
>
> This **global pointer** stores **leftover bytes** already read past a **newline character (`'\n'`)** so **subsequent calls** to **`my_readline(fd)`** can **immediately serve** the **next line** without **losing data** or **re-reading**.
>
> **Static variables** are **strictly avoided** throughout the **entire implementation**.
>
> <br />
> <br />
>
> #### 2. String and Memory Helper Functions
> <br>
>
> **`readline_strlen(const char *str)`**:
>
> Safely returns the **length** of a **null-terminated string**, returning **`0`** when **`str` is `NULL`**.
>
> <br />
>
> **`readline_copy_bytes(char *dst, const char *src, size_t count)`**:
>
> Copies **`count` raw bytes** from **`src`** to **`dst`** without relying on **unauthorized standard library functions** such as **`memcpy()`**.
>
> <br />
>
> **`readline_dup_range(const char *src, size_t len)`**:
>
> Allocates **`len + 1` bytes** on the **heap**, copies **`len` bytes** from **`src`**, and appends **`'\0'`**, returning **`NULL`** if **`malloc()` fails**.
>
> <br />
>
> **`readline_find_newline(const char *buf, size_t start, size_t len, size_t *index)`**:
>
> Scans **`buf`** strictly within **`[start, len)`** for the **first occurrence of `'\n'`**. When found, it writes the **position** to **`*index`** and returns **`1`**, avoiding **redundant scans** of **already-checked prefixes**.
>
> <br />
> <br />
>
> #### 3. Dynamic Buffer Growth and Line Extraction
> <br>
>
> **`readline_append_chunk(char **buf, size_t *len, size_t *cap, const char *chunk, size_t chunk_len)`**:
>
> Appends each newly read **chunk** to a **dynamically growing working buffer** using **geometric capacity doubling** (starting at **`64` bytes**), with **integer overflow guards** before **allocation**. This guarantees **linear $O(N)$ time complexity** even when reading **very long lines** with **`READLINE_READ_SIZE = 1`**.
>
> <br />
>
> **`readline_extract_line(char *buf, size_t len, int has_newline, size_t newline_index)`**:
>
> Handles **final line construction** uniformly across both **newline-terminated** and **EOF-terminated** lines:
>
> - **Empty buffer (`!buf || len == 0`)**: Frees **`buf`** and returns **`NULL`**.
> - **No newline (`!has_newline`)**: Duplicates the **entire remaining content** (last line without trailing `'\n'`), frees **`buf`**, and leaves **`readline_storage` as `NULL`**.
> - **Newline found (`has_newline`)**: Allocates the **line prefix** up to **`newline_index`** (returning **`""`** for **empty lines**), stores any **remaining suffix** in **`readline_storage`**, and frees **`buf`**.
>
> <br />
> <br />
>
> #### 4. State Reset (`init_my_readline`)
> <br>
>
> **`init_my_readline(void)`**:
>
> Releases any **allocated memory** held by **`readline_storage`** via **`free()`** and resets **`readline_storage` to `NULL`**. Calling this **function** between **different files** or **streams** prevents **stale leftovers** and eliminates **memory leaks**.
>
> <br />
> <br />
>
> #### 5. Core Line Reader (`my_readline`)
> <br>
>
> **`my_readline(int fd)`** validates **`fd >= 0`** and **`READLINE_READ_SIZE > 0`**, returning **`NULL`** immediately on **invalid parameters**.
>
> It first checks whether **`readline_storage`** already contains a **complete line** (`'\n'`). If so, it **extracts and returns it immediately** without invoking **`read()`**—a critical behavior for **interactive `stdin` streams** and **pipes**.
>
> Otherwise, it **reads chunks** of size **`READLINE_READ_SIZE`** until **`'\n'`** is encountered, **`read()` returns `0` (EOF)**, or an **error occurs (`bytes_read < 0`)**, cleanly freeing all **temporary buffers** on every **exit path**.
>
> <br />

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
<br />
<br />

<div align="center">

<h2 id="more-information">{🗞️}\ More Information</h2>

<br />

</div>

> ---
>
> **Beyond basic file reading**, this project **demonstrates heap-versus-stack memory discipline**, **manual buffer management**, and **exact POSIX stream semantics** using only **`malloc()`**, **`free()`**, and **`read()`**.
>
> By strictly avoiding **static variables**, **multiline macros**, and **unauthorized functions** such as **`lseek()`**, **`fread()`**, or **`fopen()`**, the **implementation stays fully compliant** with **project constraints** while handling **edge cases** like **empty lines (`""`)**, **files without a trailing newline**, **arbitrary `READLINE_READ_SIZE` values**, **invalid descriptors**, and **out-of-memory failures** without **leaks**.
>
> ---

<br />
<br />

> [!WARNING]
>
> **Compilation Workflow**:
>
> <br />
>
> **`my_readline.c`** declares **`extern int READLINE_READ_SIZE;`** and does not define **`main()`**. Compile it together with a **caller file** (for example **`main.c`**) that defines **`int READLINE_READ_SIZE = 512;`**:
>
> ```bash
> gcc -Wall -Wextra -Werror main.c my_readline.c -o my_readline
> ```
>
> <br />
>
> On **Linux / POSIX** toolchains with **AddressSanitizer**, verify **zero memory leaks** and **zero out-of-bounds accesses** using:
>
> ```bash
> gcc -Wall -Wextra -Werror -g3 -fsanitize=address main.c my_readline.c -o my_readline
> ```
>
> <br />
>
> To **remove** the **compiled executable**, run:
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
> **Make sure** you have **installed** on your **system**:
>
> <br />
>
> <a href="https://code.visualstudio.com/docs/cpp/config-mingw" target="_blank" rel="noopener">
>  <img src="./Readme_assets/GccBadge.svg" alt="GCC Badge" width="80" height="50" />
> </a>
>
> <br />
> <br />
> <br />
> <br />
>
> **Create a caller `main.c` file** (matching the standard project harness):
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
> int main(void)
> {
>     char *str = NULL;
>     int fd = open("./file.txt", O_RDONLY);
>
>     while ((str = my_readline(fd)) != NULL)
>     {
>         printf("%s\n", str);
>         free(str);
>     }
>     close(fd);
>     init_my_readline();
>     return 0;
> }
> ```
>
> <br />
>
> **To compile the project**, execute the following terminal command:
>
> ```bash
> gcc -Wall -Wextra -Werror main.c my_readline.c -o my_readline
> ```
>
> <br />
>
> **To execute the program** (or test **standard input redirection**), run:
>
> ```bash
> ./my_readline
> echo "hello" | ./my_readline
> ```
>
> <br />
>
> On **Windows**, **depending** on your **compiler environment**, the **executable** can be **launched using**:
>
> ```bash
> ./my_readline.exe
> ```
>
> <br />
>
> The **project** can also be **downloaded directly from GitHub**.
>
> ---

<br />
<br />
<br />


| File | Description |
|:---:|:---:|
| **my_readline.c** | The **core C source file** implementing **`my_readline(int fd)`**, **`init_my_readline(void)`**, and all **internal buffer management helpers**. |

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
    style Readline fill:#0D9488,stroke:#F5F5F0,stroke-width:2px,color:#fff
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
> **Future improvements** could **extend the internal storage structure** to track **independent remainder buffers per file descriptor**, enabling **interleaved line reading** across **multiple open streams simultaneously**.
>
> **Another possible enhancement** would be to **expose a header file (`my_readline.h`)** alongside **configurable delimiter support**, allowing callers to **tokenize streams** on **arbitrary characters** beyond **`'\n'`** while retaining **zero-leak guarantees**.
>
> ---

<br />
<br />

<div align="center">

<h2 id="credits">{📌}\ Credits</h2>

</div>

<br />

<p align="center">

<a href="https://github.com/EliasFCS" target="_blank" rel="noopener">
  <img src="./Readme_assets/CreditBadge.svg" alt="EliasFCS Badge" width="450" height="54" />
</a>