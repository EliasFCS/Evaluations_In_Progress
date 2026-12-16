<p align="center">
<img src="./Readme_assets/Banner.svg" alt= "Banner" width="100%" height="auto" />
</p>

<br />

<div align="center">
  <a href="https://code.visualstudio.com/docs/cpp/config-mingw" target="_blank" rel="noopener">
    <img src="./Readme_assets/MakeFileBadge.svg" alt="Makefile Badge" width="180" height="35" />
  </a>
  &nbsp;&nbsp;
  <a href="https://koor.fr" target="_blank" rel="noopener">
    <img src="./Readme_assets/HeaderCBadge.svg" alt="Header C Badge" width="180" height="35" />
  </a>
  &nbsp;&nbsp;
  <a href="https://koor.fr" target="_blank" rel="noopener">
    <img src="./Readme_assets/CBadge.svg" alt="Language C Badge" width="180" height="35" />
  </a>
  &nbsp;&nbsp;
  <a href="https://learn.microsoft.com/fr-fr/windows/wsl/install" target="_blank" rel="noopener">
    <img src="./Readme_assets/WSLBadge.svg" alt="WSL Badge" width="180" height="35" />
  </a>
</div>


<br />
<br />
<br />
<br />
<br />
<br />

<div align="center">

# Tar

<br />

<img src="./Readme_assets/ReadmeRessource.jpg" alt="Description" width="200" align="center">

<br/>

*"Picture of a tape archive"*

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

> Clickable Buttons !

</div>

<br />
<br />


<div align="center">

<h2 id="context">{📚}\ Context</h2>

</div>

<br />

> ---
>
> The objective of this project is to **recreate a functional version of the Unix `tar` command**, using the **C programming language** and a strictly restricted set of system calls and standard functions.
>
> The original **`tar` command** (*Tape Archive*) bundles multiple files and directories into a single archive file while preserving metadata such as permissions, ownership, timestamps, and symbolic links.
>
> The project specifications require a custom implementation named **`my_tar`**, compatible with the **POSIX/USTAR 512-byte archive format** (readable by standard `tar`), with **no global variables** and without using standard library helpers such as `printf`, `strlen`, or `memcpy`.
>
> The program must support five operating modes along with the archive-file option:
>
> * **`-c`**: Creates a new archive containing the specified files and directories.
>
> * **`-r`**: Appends new entries to the end of an existing archive (`-f` required).
>
> * **`-t`**: Lists archive contents to standard output, with optional filename filtering.
>
> * **`-u`**: Updates an archive by appending entries only when they are missing or have a newer modification timestamp (`-f` required).
>
> * **`-x`**: Extracts entries from the archive to disk, restoring permissions and timestamps (later duplicates overwrite earlier ones).
>
> * **`-f file`**: Specifies the archive filename, or `-` for standard input / standard output.
>
> To meet these requirements, I structured the project in **C11** across modular source files covering CLI parsing, USTAR header serialization, low-level archive I/O, archive creation/appending, and listing/extraction.
>
> The main objective is not simply to pack files together. It is to understand binary archive framing, 512-byte block alignment, octal header checksums, low-level POSIX file descriptors, and filesystem metadata preservation.
>
> ---

<br />

<div align="center">

<img src="./Readme_assets/ReadmeRessource1.jpg" alt="C Logo" width="200" align="center">

<br />

*"Language C Logo"*


<br />
<br />

<h2 id="guide">{📖}\ Guide</h2>

</div>

<br />

> <a href="https://docs.getbifrost.ai/deployment-guides/how-to/install-make" target="_blank" rel="noopener">
>  <img src="./Readme_assets/MakeFileBadge.svg" alt="Makefile Badge" width="250" height="50" />
> </a>
> <br>
> <br>
>
> First, I created a **`Makefile`** to compile the project using **`gcc`** with strict compiler options (**`-Wall -Wextra -Werror -std=c11`**).
>
> These flags enable comprehensive compiler warnings, enforce ISO C11 compliance, and treat every warning as a build error so potential issues are caught immediately.
>
> The Makefile compiles each `.c` source file into an object file (depending on **`my_tar.h`**) and links them into the final **`my_tar` executable**.
>
> <br>
>
> #### Compilation & Build:
>
> The project uses **`gcc`** to compile the C source files. The following compiler flags are applied:
>
> * **`-Wall`**: Enables standard compiler warnings.
>
> * **`-Wextra`**: Enables additional warnings not covered by `-Wall`.
>
> * **`-Werror`**: Treats all compiler warnings as errors.
>
> * **`-std=c11`**: Enforces the ISO C11 language standard.
>
> <br>
>
> #### Available Rules:
>
> * **`make`**: Compiles all source files and generates the **`my_tar`** executable.
>
> <br>
>
> * **`make clean`**: Removes the generated object files (`.o`).
>
> <br>
>
> * **`make fclean`**: Removes object files and the generated **`my_tar`** executable.
>
> <br>
>
> * **`make re`**: Performs a clean re-compilation of the entire project.

```Makefile
NAME	= my_tar
CC	= gcc
CFLAGS	= -Wall -Wextra -Werror -std=c11

SRCS	= main.c \
	  utils.c \
	  archive_io.c \
	  ops_create.c \
	  ops_extract.c

OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

%.o: %.c my_tar.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
```

<br />
<br />
<br />
<br />

> <a href="https://koor.fr/C/Tutorial/Qualificateurs.wp" target="_blank" rel="noopener">
>  <img src="./Readme_assets/HeaderCBadge.svg" alt="Header C Badge" width="150" height="50" />
> </a>
> <br>
> <br>
>
> Next, I created a **central header file (`my_tar.h`)** to declare the 512-byte USTAR header structure, operating mode enums, CLI options structure, platform compatibility macros, and shared function prototypes.
>
> #### System Headers:
>
> * **`<stdlib.h>`**: Provides `malloc()` and `free()` for dynamic path buffers, argument match arrays, and directory metadata stacks.
> * **`<sys/stat.h>` & `<sys/types.h>`**: Provide `struct stat`, `stat()`, `lstat()`, `chmod()`, `mkdir()`, and file-type macros (`S_ISREG`, `S_ISDIR`, `S_ISLNK`).
> * **`<dirent.h>`**: Provides `DIR`, `struct dirent`, `opendir()`, `readdir()`, and `closedir()` for recursive directory archiving.
> * **`<fcntl.h>` & `<unistd.h>`**: Provide low-level file descriptor operations (`open()`, `read()`, `write()`, `lseek()`, `close()`, `readlink()`, `symlink()`, `unlink()`).
> * **`<utime.h>` & `<time.h>`**: Provide `utime()` and `time_t` for timestamp comparison and restoration.
> * **`<pwd.h>`, `<grp.h>`, `<sys/sysmacros.h>`**: Guarded via `__has_include` to populate `uname`, `gname`, `devmajor`, and `devminor` when available on POSIX systems.
>
> #### Main Structures:
>
> **`t_tar_header`**
>
> Models the exact **512-byte POSIX/USTAR header block**: `name[100]`, `mode[8]`, `uid[8]`, `gid[8]`, `size[12]`, `mtime[12]`, `chksum[8]`, `typeflag`, `linkname[100]`, `magic[6]`, `version[2]`, `uname[32]`, `gname[32]`, `devmajor[8]`, `devminor[8]`, `prefix[155]`, and `pad[12]`.
>
> **`t_mode` & `t_opts`**
>
> Store the active mode (`MODE_CREATE`, `MODE_APPEND`, `MODE_LIST`, `MODE_UPDATE`, `MODE_EXTRACT`), archive path (`file`), argument count/vector (`argc`, `argv`), and index of the first path operand (`arg_start`).

> [!NOTE]
> **`my_tar.h`** also handles cross-platform portability with `TAR_O_BINARY`, `TAR_MKDIR`, and fallback `lstat` definitions so the same codebase builds cleanly on both POSIX/Linux and Windows MinGW environments.

```c
#ifndef MY_TAR_H
#define MY_TAR_H

#define _POSIX_C_SOURCE 200809L

#include <stddef.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <utime.h>
#include <errno.h>

#if defined(__has_include)
# if __has_include(<pwd.h>)
#  include <pwd.h>
#  define HAS_PWD_H 1
# endif
# if __has_include(<grp.h>)
#  include <grp.h>
#  define HAS_GRP_H 1
# endif
# if __has_include(<sys/sysmacros.h>)
#  include <sys/sysmacros.h>
#  define HAS_SYSMACROS_H 1
# endif
#endif

#define BLOCK_SIZE 512

typedef struct s_tar_header {
	char	name[100];
	char	mode[8];
	char	uid[8];
	char	gid[8];
	char	size[12];
	char	mtime[12];
	char	chksum[8];
	char	typeflag;
	char	linkname[100];
	char	magic[6];
	char	version[2];
	char	uname[32];
	char	gname[32];
	char	devmajor[8];
	char	devminor[8];
	char	prefix[155];
	char	pad[12];
}	t_tar_header;

typedef enum e_mode {
	MODE_NONE = 0,
	MODE_CREATE,
	MODE_APPEND,
	MODE_LIST,
	MODE_UPDATE,
	MODE_EXTRACT
}	t_mode;

typedef struct s_opts {
	t_mode		mode;
	const char	*file;
	int			argc;
	char		**argv;
	int			arg_start;
}	t_opts;

#endif
```

<br />
<br />
<br />
<br />

> ---
>
> Next, I implemented the **archive engine in C**, splitting the codebase into focused modules for **CLI parsing**, **USTAR serialization & string helpers**, **block-level archive I/O**, **archive creation/appending**, and **listing/extraction**.
>
> ---

<br />

> <a href="https://koor.fr/C/Tutorial/Index.wp" target="_blank" rel="noopener">
>  <img src="./Readme_assets/CBadge.svg" alt="C Badge" width="250" height="50" />
> </a>
>
> <br />
>
> ### main.c:
>
> This file provides the **program entry point and command-line parser**.
>
> * **`set_mode()`**: Ensures only one operating mode (`-c`, `-r`, `-t`, `-u`, `-x`) is selected, printing an error to `STDERR` if conflicting modes are combined.
> * **`parse_args()`**: Parses grouped or separate flags (e.g., `-cf file.tar`, `-c -f file.tar`, `-cffile.tar`, and `--`), enforces that `-f` is supplied for `-r` and `-u`, and records `arg_start`.
> * **`main()`**: Dispatches execution to `run_create()`, `run_append_or_update()`, `run_list()`, or `run_extract()`.

```c
int	main(int argc, char **argv)
{
	t_opts	opts;

	if (parse_args(argc, argv, &opts) != 0)
		return (1);
	if (opts.mode == MODE_CREATE)
		return (run_create(&opts));
	if (opts.mode == MODE_APPEND)
		return (run_append_or_update(&opts, 0));
	if (opts.mode == MODE_UPDATE)
		return (run_append_or_update(&opts, 1));
	if (opts.mode == MODE_LIST)
		return (run_list(&opts));
	if (opts.mode == MODE_EXTRACT)
		return (run_extract(&opts));
	return (1);
}
```

<br />
<br />
<br />
<br />

> <a href="https://koor.fr/C/Tutorial/Index.wp" target="_blank" rel="noopener">
>  <img src="./Readme_assets/CBadge.svg" alt="C Badge" width="250" height="50" />
> </a>
>
> <br />
>
> ### utils.c:
>
> Because `<string.h>` and `<stdio.h>` functions are disallowed, **`utils.c`** implements custom string, memory, output, octal, and USTAR header utilities:
>
> 1. **String, Memory & Output Helpers**: `tar_strlen()`, `tar_strcmp()`, `tar_strncmp()`, `tar_memcpy()`, `tar_memset()`, `tar_strcpy()`, `tar_strcat()`, `tar_strncpy()`, `put_out()`, and `put_err()` / `put_err2()` / `put_err3()` writing directly to `STDOUT_FILENO` and `STDERR_FILENO`.
> 2. **Octal & Checksum Logic**: `parse_octal()`, `write_octal()`, `compute_checksum()` (summing all 512 bytes while treating the 8-byte `chksum` field as ASCII spaces), `verify_checksum()`, and `is_zero_block()`.
> 3. **Path Normalization & USTAR Headers**: `set_header_path()` (splitting paths > 99 bytes across `prefix[155]` and `name[100]`), `extract_header_name()`, `names_match_norm()`, `entry_matches_arg()`, and `build_header()` (populating `mode`, `uid`, `gid`, `size`, `mtime`, `typeflag`, `linkname`, `"ustar\0"` + `"00"`, `uname`, `gname`, `devmajor`, `devminor`, and checksum).

```c
unsigned int	compute_checksum(const t_tar_header *hdr)
{
	const unsigned char	*p;
	unsigned int		sum;
	size_t				i;

	p = (const unsigned char *)hdr;
	sum = 0;
	i = 0;
	while (i < BLOCK_SIZE)
	{
		if (i >= 148 && i < 156)
			sum += (unsigned char)' ';
		else
			sum += p[i];
		i++;
	}
	return (sum);
}
```

<br />
<br />
<br />
<br />

> <a href="https://koor.fr/C/Tutorial/Index.wp" target="_blank" rel="noopener">
>  <img src="./Readme_assets/CBadge.svg" alt="C Badge" width="250" height="50" />
> </a>
>
> <br />
>
> ### archive_io.c:
>
> This file manages **low-level file descriptor operations and archive navigation**:
>
> * **`open_archive_read()` / `open_archive_write()` / `open_archive_rdwr()`**: Handle regular archive files as well as `STDIN_FILENO` / `STDOUT_FILENO` when `-f` is omitted or `-`, using `TAR_O_BINARY` for binary integrity.
> * **`read_full()` / `write_full()`**: Retry on `EINTR` and loop until the requested byte count is transferred or EOF is reached.
> * **`write_zero_blocks()` & `skip_data_blocks()`**: Write the two 512-byte end-of-archive zero blocks and skip padded file payload blocks (using `lseek()` with a `read_full()` fallback for pipes).
> * **`find_eoa_offset()`**: Walks header blocks and data payloads from offset `0` to locate the first end-of-archive zero block so `-r` and `-u` overwrite the trailing zero blocks cleanly instead of appending after them.
> * **`find_entry_mtime()`**: Scans archive headers up to `limit` and returns the latest stored `mtime` for matching entries (normalized so `dir` matches `dir/`).

```c
off_t	find_eoa_offset(int fd)
{
	unsigned char	block[BLOCK_SIZE];
	ssize_t			n;
	off_t			pos;

	if (lseek(fd, 0, SEEK_SET) < 0)
		return (-1);
	pos = 0;
	while (1)
	{
		t_tar_header	*hdr;
		unsigned long	fsize;
		unsigned long	data_blocks;

		n = read_full(fd, block, BLOCK_SIZE);
		if (n < 0)
			return (-1);
		if (n == 0)
			return (pos);
		if (n < BLOCK_SIZE)
			return (-1);
		if (is_zero_block(block))
			return (pos);
		hdr = (t_tar_header *)block;
		if (!verify_checksum(hdr))
			return (-1);
		fsize = parse_octal(hdr->size, sizeof(hdr->size));
		data_blocks = fsize / BLOCK_SIZE + (fsize % BLOCK_SIZE != 0);
		pos += BLOCK_SIZE + (off_t)(data_blocks * BLOCK_SIZE);
		if (lseek(fd, pos, SEEK_SET) < 0)
			return (-1);
	}
}
```

<br />
<br />
<br />
<br />

> <a href="https://koor.fr/C/Tutorial/Index.wp" target="_blank" rel="noopener">
>  <img src="./Readme_assets/CBadge.svg" alt="C Badge" width="250" height="50" />
> </a>
>
> <br />
>
> ### ops_create.c:
>
> This file implements **archive creation (`-c`), appending (`-r`), and updating (`-u`)**:
>
> 1. **`write_file_entry()`**: Validates and opens readable regular files before emitting the 512-byte header, then streams file contents in 512-byte chunks, zero-padding the final partial block.
> 2. **`archive_path()`**: Uses `lstat()` to inspect each path (printing `my_tar: <path>: Cannot stat: No such file or directory` on failure), writes the entry when creating/appending or when `only_if_newer` detects a missing or newer `st_mtime`, and recursively traverses subdirectories via `opendir()` / `readdir()` / `closedir()`.
> 3. **`run_create()` & `run_append_or_update()`**: Write entries in command-line order and terminate the archive with two 512-byte zero blocks.

```c
int	run_create(const t_opts *opts)
{
	int		out_fd;
	int		i;
	int		err;

	out_fd = open_archive_write(opts->file, 1);
	if (out_fd < 0)
		return (1);
	err = 0;
	i = opts->arg_start;
	while (i < opts->argc)
	{
		if (archive_path(out_fd, opts->argv[i], 0, NULL) != 0)
			err = 1;
		i++;
	}
	if (write_zero_blocks(out_fd, 2) != 0)
		err = 1;
	if (out_fd != STDOUT_FILENO)
		close(out_fd);
	return (err);
}
```

<br />
<br />
<br />
<br />

> <a href="https://koor.fr/C/Tutorial/Index.wp" target="_blank" rel="noopener">
>  <img src="./Readme_assets/CBadge.svg" alt="C Badge" width="250" height="50" />
> </a>
>
> <br />
>
> ### ops_extract.c:
>
> This file implements **archive listing (`-t`) and extraction (`-x`)**:
>
> 1. **Table of Contents (`run_list()`)**: Reads each 512-byte header, verifies its checksum, extracts the full USTAR path, prints matching entry names to `STDOUT`, skips payload blocks, and reports any unmatched CLI filters on `STDERR`.
> 2. **Extraction (`run_extract()` & `extract_single_entry()`)**: Handles directories (`typeflag == '5'`), symbolic links (`typeflag == '2'`), and regular files (`'0'` / `'\0'`), unlinking existing files so duplicate archive entries overwrite earlier copies.
> 3. **Deferred Directory Metadata**: Collects created directories in a `t_dir_meta` stack (`push_dir_meta()` / `apply_and_free_dir_metas()`) so directory permissions and `utime` timestamps are applied in reverse order after all inner files have been extracted.

```c
static void	apply_and_free_dir_metas(t_dir_meta *head)
{
	t_dir_meta		*next;
	struct utimbuf	ut;

	while (head != NULL)
	{
		next = head->next;
		chmod(head->path, head->mode);
		ut.actime = head->mtime;
		ut.modtime = head->mtime;
		utime(head->path, &ut);
		free(head->path);
		free(head);
		head = next;
	}
}
```

<br />
<br />
<br />
<br />

<div align="center">

<h2 id="more-information">{🗞️}\ More Information</h2>

<em>Technical overview of supported modes, USTAR format rules, system calls, and CLI examples.</em>

<br />

</div>

> ---
>
> #### 1. Command-Line Modes & Options:
>
> | Option | Description |
> |:---:|:---|
> | **`-c`** | Creates a new archive containing the specified files and directories. |
> | **`-r`** | Appends new entries to the end of an existing archive (`-f` required). |
> | **`-t`** | Lists archive contents to `stdout` (all entries, or filtered by arguments). |
> | **`-u`** | Appends entries only if absent or newer than the archive copy (`-f` required). |
> | **`-x`** | Extracts archive contents to disk; later duplicates overwrite earlier ones. |
> | **`-f file`** | Reads from or writes to `file` (or `-` for `stdin` / `stdout`). |
>
> <br />
>
> #### 2. Custom String, Memory & I/O Utilities:
>
> | Helper | Responsibility |
> |:---:|:---|
> | **`tar_strlen()` / `tar_strcmp()` / `tar_strncmp()`** | Compute string lengths and compare strings without `<string.h>`. |
> | **`tar_memcpy()` / `tar_memset()`** | Copy and zero-fill raw 512-byte header and payload buffers. |
> | **`tar_strcpy()` / `tar_strcat()` / `tar_strncpy()`** | Build child paths and safely copy bounded header fields. |
> | **`put_out()` / `put_err()`** | Write listings and error messages directly to `STDOUT_FILENO` / `STDERR_FILENO`. |
>
> <br />
>
> #### 3. Allowed System Calls & Library Functions:
>
> | Function | Responsibility |
> |:---:|:---|
> | **`open()` / `read()` / `write()` / `lseek()` / `close()`** | Low-level binary archive and file I/O. |
> | **`stat()` / `lstat()` / `readlink()` / `symlink()` / `unlink()`** | Metadata inspection, symlink handling, and file replacement. |
> | **`mkdir()` / `chmod()` / `utime()`** | Directory creation and permission/timestamp restoration. |
> | **`opendir()` / `readdir()` / `closedir()`** | Recursive directory traversal when archiving directories. |
> | **`getpwuid()` / `getgrgid()` / `major()` / `minor()`** | Optional POSIX user, group, and device metadata in USTAR headers. |
> | **`malloc()` / `free()`** | Dynamic allocation for paths, filter tracking, and directory metadata. |
>
> <br />
>
> #### 4. USTAR Header & Archive Framing:
>
> * Every archive entry starts with a **512-byte header** (`magic = "ustar"`, `version = "00"`).
> * Regular file payloads are padded with zero bytes to the next **512-byte block boundary**.
> * Checksums sum all 512 unsigned bytes with the 8-byte `chksum` field counted as `' '` (`0x20`), formatted as 6 octal digits + `\0` + `' '`.
> * Every archive terminates with **two 512-byte zero blocks** (1024 zero bytes).
>
> <br />
>
> #### 5. Append & Update Behaviour (`-r` / `-u`):
>
> | Mode | End-of-Archive Handling | Entry Condition |
> |:---:|:---|:---|
> | **`-r`** | Overwrites the two trailing zero blocks via `find_eoa_offset()` | Appends every specified path and its directory contents |
> | **`-u`** | Overwrites the two trailing zero blocks via `find_eoa_offset()` | Appends only if missing or `st_mtime > archive_mtime` |
>
> <br />
>
> #### 6. Error Handling & Exit Status:
>
> * Returns **`0`** on success and **`> 0`** (`1`) when any error occurs.
> * Missing source operand: `my_tar: <file>: Cannot stat: No such file or directory` on `STDERR`.
> * Unreadable/missing archive: `my_tar: Cannot open <archive>` on `STDERR`.
> * Missing `-f` for `-r` or `-u`: `my_tar: -f option is required for -r and -u` on `STDERR`.
>
> ---

> [!NOTE]
> #### Usage Examples:
>
> <br/>
>
> * **Create an archive**:
>
> ```bash
> ./my_tar -cf file.tar source.c source.h
> ```
>
> <br/>
>
> * **List archive contents (all or filtered)**:
>
> ```bash
> ./my_tar -tf file.tar
> ```
>
> ```bash
> ./my_tar -tf file.tar source.c source.h
> ```
>
> <br/>
>
> * **Verify compatibility with system `tar`**:
>
> ```bash
> tar -tf file.tar
> ```
>
> <br/>
>
> * **Append entries (`-r`) or update modified entries (`-u`)**:
>
> ```bash
> ./my_tar -rf file.tar other.c
> ```
> ```bash
> ./my_tar -uf file.tar source.c
> ```
>
> <br/>
>
> * **Extract entries (`-x`)**:
>
> ```bash
> ./my_tar -xf file.tar
> ```
>
> <br/>
>
> #### Available Rules Recap:
>
> ```bash
> make
> ```
>
> **Compiles the project** and generates the **`my_tar`** executable.
>
> <br/>
>
> ```bash
> make clean
> ```
>
> **Removes object files** (`.o`).
>
> <br/>
>
> ```bash
> make fclean
> ```
>
> **Removes object files** and the generated executable.
>
> <br/>
>
> ```bash
> make re
> ```
>
> Performs a **clean re-compilation**.

<br />
<br />

> [!WARNING]
> **Before executing the program:** Make sure to compile the project first by running the following command in your terminal:
>
> ```bash
> make
> ```

<br />
<br />
<br />

<div align="center">

<h2 id="download">{📥}\ Download</h2>

</div>

<br />

> ---
>
> #### Prerequisites:
> **Make sure** you have **installed** on your **system**:
>
> <br>
>
> <a href="https://code.visualstudio.com/docs/cpp/config-mingw" target="_blank" rel="noopener">
> <img src="./Readme_assets/GccBadge.svg" alt="GCC Badge" width="80" height="50" />
> </a>
>  ,
> &nbsp;
> <a href="https://docs.getbifrost.ai/deployment-guides/how-to/install-make" target="_blank" rel="noopener">
> <img src="./Readme_assets/MakeFileBadge.svg" alt="Makefile Badge" width="150" height="50" />
> </a>
> &nbsp;
> and
> &nbsp;
> <a href="https://learn.microsoft.com/fr-fr/windows/wsl/install" target="_blank" rel="noopener">
> <img src="./Readme_assets/WSLBadge.svg" alt="WSL Badge" width="80" height="50" />
> </a>
> (if you use windows).
>
> <br>
> <br>
> <br>
> <br>
>
> To **compile the project**, run the following terminal command:
>
> ```bash
> make
> ```
>
> <br />
> <br />
>
> To **execute the program**:
>
> ```bash
> ./my_tar -cf file.tar source.c source.h
> ```
>
> <br />
> <br />
>
> The project can be downloaded directly from **GitHub**.
>
> ---

<br />
<br />
<br />

| File | Description |
|:---:|:---|
| **Makefile** | Compiles the C sources with `-Wall -Wextra -Werror -std=c11` and builds `my_tar`. |
| **my_tar.h** | Declares the USTAR header struct, mode/option structs, macros, and prototypes. |
| **main.c** | Parses CLI flags/options and dispatches to the selected archive operation. |
| **utils.c** | Implements custom string/memory helpers, octal conversion, checksums, and path matching. |
| **archive_io.c** | Handles binary archive descriptors, full block I/O, EOA lookup, and mtime lookup. |
| **ops_create.c** | Implements `-c` (create), `-r` (append), `-u` (update), and directory recursion. |
| **ops_extract.c** | Implements `-t` (list), `-x` (extract), overwrite handling, and metadata restoration. |
| **README.md** | Provides project documentation, usage instructions, and technical explanations. |

<br />
<br />

```text
{🗂️}: 6-My_Tar/
|
├── [📁]Readme_assets/
│   └── *All the assets of the "[📖]/README.md"*
|
├── [⚙️]/Makefile
├── [🧩]/my_tar.h
├── [📄]/main.c
├── [📄]/utils.c
├── [📄]/archive_io.c
├── [📄]/ops_create.c
├── [📄]/ops_extract.c
└── [📖]/README.md
```

<br />
<br />

<div align="center">

```mermaid
flowchart TB

    Makefile[Makefile]
    Header[my_tar.h]

    Main[main.c] --> Obj1[main.o]
    Utils[utils.c] --> Obj2[utils.o]
    ArchIO[archive_io.c] --> Obj3[archive_io.o]
    Create[ops_create.c] --> Obj4[ops_create.o]
    Extract[ops_extract.c] --> Obj5[ops_extract.o]

    Header -.-> Main
    Header -.-> Utils
    Header -.-> ArchIO
    Header -.-> Create
    Header -.-> Extract

    Makefile --> Obj1
    Makefile --> Obj2
    Makefile --> Obj3
    Makefile --> Obj4
    Makefile --> Obj5

    Obj1 --> Executable((" my_tar 'Executable'"))
    Obj2 --> Executable
    Obj3 --> Executable
    Obj4 --> Executable
    Obj5 --> Executable

    style Makefile fill:#f5533b,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Header fill:#a770c9,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Executable fill:#232323,stroke:#F5F5F0,stroke-width:2px,color:#fff

    style Main fill:#283593,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Utils fill:#283593,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style ArchIO fill:#283593,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Create fill:#283593,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Extract fill:#283593,stroke:#F5F5F0,stroke-width:2px,color:#fff

    style Obj1 fill:#455a64,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Obj2 fill:#455a64,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Obj3 fill:#455a64,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Obj4 fill:#455a64,stroke:#F5F5F0,stroke-width:2px,color:#fff
    style Obj5 fill:#455a64,stroke:#F5F5F0,stroke-width:2px,color:#fff
```

*"Project Composition"*

</div>

<br />
<br />
<br />
<br />
<br />
<br />

<div align="center">

<h2 id="future">{🌌}\ Future</h2>

</div>

<br />

> ---
>
> **Beyond Basic Archiving: Towards a Full-Featured Tape Archive Tool**
>
> The current version of **`my_tar`** establishes a solid foundation for USTAR archive creation, appending, updating, listing, and extraction in C without relying on high-level standard library helpers.
>
> The next step would be to expand archive format support and operator conveniences while preserving a clean, modular architecture.
>
> Possible improvements include:
>
> * **Verbose Mode (`-v`)**: Display detailed progress during archive creation, listing, and extraction (permissions, owner, size, and timestamps).
>
> <br>
>
> * **Compression Support (`-z`, `-j`)**: Integrate `gzip` or `bzip2` stream compression and decompression pipelines.
>
> <br>
>
> * **Directory Switching (`-C`)**: Allow changing the working directory before archiving or extracting files.
>
> <br>
>
> * **Extended Path & PAX Support**: Support filenames and symlink targets exceeding 255 bytes through PAX extended headers or GNU long-name blocks.
>
> <br>
>
> * **Hard Link & Special File Preservation**: Track inodes to archive and restore hard links (`typeflag '1'`) as well as device nodes and FIFOs.
>
> <br>
>
> * **Automated Compatibility Test Suite**: Add automated regression tests comparing `my_tar` archives and extractions directly against GNU `tar` and `bsdtar`.
>
> <br>
>
> **The ultimate goal is to evolve `my_tar` from a minimal POSIX archiver into a versatile archival utility while maintaining strict C11 standards and modular design.**
>
> ---

<br />
<br />
<br />
<br />
<br />
<br />

<div align="center">

<h2 id="credits">{📌}\ Credits</h2>

<br />

<p align="center">

<a href="https://github.com/EliasFCS" target="_blank" rel="noopener">
  <img src="./Readme_assets/CreditBadge.svg" alt="EliasFCS Badge" width="450" height="54" />
</a>

</div>