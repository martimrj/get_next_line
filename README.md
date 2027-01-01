*This project has been created as part of the 42 curriculum by majesus.*

# get_next_line

## Description

`get_next_line` is a C function that returns one line at a time from a file descriptor:

```c
char	*get_next_line(int fd);
```

Each call returns the next line of the file, **including** the terminating `\n`. The only exception is the last line when the file does not end with `\n`. When there is nothing left to read, or when an error occurs, the function returns `NULL`. It works with regular files, the standard input, pipes and any other readable file descriptor, and with any `BUFFER_SIZE`.

The goal of the project is to learn how to use **static variables** to keep state between function calls, and to practise reading with `read()`, dynamic memory management and careful error handling.

The bonus version handles **several file descriptors at the same time** while still using a **single static variable**.

### Files

| File | Content |
|---|---|
| `get_next_line.c` | `get_next_line` |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_grow`, `ft_substr`, `read_join` |
| `get_next_line.h` | prototypes and default `BUFFER_SIZE` |
| `get_next_line_bonus.c` / `get_next_line_utils_bonus.c` / `get_next_line_bonus.h` | bonus version (multiple file descriptors) |
| `Makefile` | builds `get_next_line.a` (`make`) or its bonus version (`make bonus`) |

## Instructions

The function is meant to be compiled together with your own program. `BUFFER_SIZE` sets how many bytes each `read()` call asks for. If it is not given, it defaults to `42`.

```bash
# mandatory part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c

# bonus part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

Example `main.c`:

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(int argc, char **argv)
{
	int		fd;
	char	*line;

	fd = 0;
	if (argc > 1)
		fd = open(argv[1], O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	return (0);
}
```

```bash
./a.out file.txt           # read from a file
printf 'a\nb\n' | ./a.out  # read from the standard input
```

The `Makefile` can also build a static library:

```bash
make                        # get_next_line.a (mandatory part)
make bonus                  # get_next_line.a with the bonus version
cc main.c get_next_line.a   # link it with your program
make clean / make fclean / make re
```

Every returned line is allocated with `malloc` and must be freed by the caller.

## Algorithm

### Overview

`read()` returns blocks of a fixed size (`BUFFER_SIZE`), but lines have any length. A block may hold only part of a line, or several lines. The function therefore keeps a **stash**: a `static char *` holding the bytes that were read but not yet returned.

Each call follows four steps:

1. **Read until there is a full line** (`read_join`). If the stash already contains `\n`, nothing is read. Otherwise, make sure the stash has room for `BUFFER_SIZE` more bytes (`ft_grow`), `read` **directly at its end**, terminate it with `'\0'` and look for `\n` **only in the bytes just read**. Stop at the first `\n`, at end of file (`read` returns `0`) or on error (`read` returns `-1`).
2. **Find where the line ends.** `nl = ft_strchr(stash, '\n')`. If there is no `\n` (the last line of the file), `nl` points to the last character instead, so the same formula works in both cases.
3. **Cut the stash in two with `ft_substr`:**
   - `line = ft_substr(stash, 0, nl - stash + 1)`, which is everything up to and including `nl`;
   - `rest = ft_substr(stash, nl - stash + 1, ...)`, which is everything after `nl`, or `NULL` if nothing is left.
4. **Free the old stash and keep only the rest** for the next call, then return the line.

Example with `"ola\nmundo\nfim"` and `BUFFER_SIZE=4`:

| Call | Stash before | Reads | Stash after reading | Returns | Stash after |
|---|---|---|---|---|---|
| 1 | `NULL` | `"ola\n"` | `"ola\n"` | `"ola\n"` | `NULL` |
| 2 | `NULL` | `"mund"`, `"o\nfi"` | `"mundo\nfi"` | `"mundo\n"` | `"fi"` |
| 3 | `"fi"` | `"m"`, EOF | `"fim"` | `"fim"` | `NULL` |
| 4 | `NULL` | EOF | `NULL` | `NULL` | `NULL` |

### Why this algorithm

- **It reads as little as possible.** Reading stops as soon as a `\n` is in the stash, so the file is never read entirely in advance, as the subject asks. At most `BUFFER_SIZE - 1` extra bytes are read past the line.
- **The stash is required by the rules.** `lseek()` and global variables are forbidden, so bytes read past the end of a line cannot be "given back" to the file. They have to survive until the next call, and a local `static` variable is the only allowed way to do that.
- **One generic helper instead of two.** Extracting the line and keeping the rest are both "copy part of the stash". A single `ft_substr` does both, which keeps `get_next_line.c` to one function and the utils file to five, within the Norm.
- **The stash grows by doubling, so reading is linear.** A simpler version joined a new string at every `read` (`strjoin`) and searched the whole stash for `\n` each time. With `BUFFER_SIZE=1` and a 10 000-character line, that copied the whole stash 10 000 times (about 150 million operations) and took 3.5 s under Valgrind. `ft_grow` only reallocates when the stash is full, and then doubles its capacity, so a line of `n` bytes needs only about `log2(n)` copies. The same test now takes 0.5 s.
- **Memory is allocated with `malloc`, never on the stack.** A `char buffer[BUFFER_SIZE + 1]` would overflow the stack with `BUFFER_SIZE=10000000`. The stash itself is the read buffer, so no extra buffer is needed.
- **Error handling is simple.** If `ft_grow` fails it frees the stash and returns `NULL`. If `read` returns `-1`, or nothing at all was read, `read_join` frees the stash and returns `NULL`, and the static is reset.
- **Memory ownership is simple.** `ft_grow` frees the old stash whenever it moves it. After `free(stash)` the static is immediately set to `rest` or `NULL`, so it never points to freed memory. The stash is never an empty string, which is why the "last character" trick in step 2 is safe.

**Trade-off:** each cut copies the rest of the stash into a new string. With a huge `BUFFER_SIZE` on a big file (the whole file read at once), every line copies what is left, which costs quadratic time. The output is still correct. For normal files and buffer sizes this is negligible, and the simplicity was preferred.

### Bonus

The single static becomes an array indexed by file descriptor, `static char *s[1024]`, so each fd has its own stash and reading from fd 3, 4 and 5 in turn never mixes their content. File descriptors outside `[0, 1023]` return `NULL`. The helper functions are identical, because they only receive a `char *` and do not care where it comes from.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`
- [C static variables (cppreference: storage duration)](https://en.cppreference.com/w/c/language/storage_duration)
- [File descriptors (Wikipedia)](https://en.wikipedia.org/wiki/File_descriptor)
- [Valgrind quick start](https://valgrind.org/docs/manual/quick-start.html), used to check for memory leaks
- The 42 Norm (`norminette`)

### Use of AI

An AI assistant (Claude) was used during this project as a reviewer and tutor.

Every part of the code was reviewed, tested and studied by me, and I can explain how it works.
