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
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_strjoin`, `ft_substr`, `read_join` |
| `get_next_line.h` | prototypes and default `BUFFER_SIZE` |
| `get_next_line_bonus.c` / `get_next_line_utils_bonus.c` / `get_next_line_bonus.h` | bonus version (multiple file descriptors) |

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

Every returned line is allocated with `malloc` and must be freed by the caller.

## Algorithm

### Overview

`read()` returns blocks of a fixed size (`BUFFER_SIZE`), but lines have any length. A block may hold only part of a line, or several lines. The function therefore keeps a **stash**: a `static char *` holding the bytes that were read but not yet returned.

Each call follows four steps:

1. **Read until there is a full line** (`read_join`). While the stash does not contain `\n`, read up to `BUFFER_SIZE` bytes into a temporary buffer, terminate it with `'\0'` and append it to the stash. Stop at the first `\n`, at end of file (`read` returns `0`) or on error (`read` returns `-1`).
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
- **The buffer is allocated with `malloc`, not on the stack.** A `char buffer[BUFFER_SIZE + 1]` would overflow the stack with `BUFFER_SIZE=10000000`.
- **Error handling has a single exit.** In `read_join`, any failure (`malloc` of the buffer, `read` returning `-1`, `malloc` inside `ft_strjoin`) sets `bytes = -1`. Everything is then freed in one place, and the stash is reset to `NULL`.
- **Memory ownership is simple.** `ft_strjoin` frees its first argument, so `stash = ft_strjoin(stash, buffer)` never leaks. After `free(stash)` the static is immediately set to `rest` or `NULL`, so it never points to freed memory. The stash is never an empty string, which is why the "last character" trick in step 2 is safe.

**Trade-off:** each `ft_strjoin` copies the whole stash, and each cut copies the rest. With a very small `BUFFER_SIZE` and very long lines, or a huge `BUFFER_SIZE` on a big file, this costs quadratic time. The output is still correct. For normal files and buffer sizes this is negligible, and the simplicity was preferred.

### Bonus

The single static becomes an array indexed by file descriptor, `static char *s[1024]`, so each fd has its own stash and reading from fd 3, 4 and 5 in turn never mixes their content. File descriptors outside `[0, 1023]` return `NULL`. The helper functions are identical, because they only receive a `char *` and do not care where it comes from.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`
- [C static variables (cppreference: storage duration)](https://en.cppreference.com/w/c/language/storage_duration)
- [File descriptors (Wikipedia)](https://en.wikipedia.org/wiki/File_descriptor)
- [Valgrind quick start](https://valgrind.org/docs/manual/quick-start.html), used to check for memory leaks
- The 42 Norm (`norminette`)

### Use of AI

An AI assistant (Claude) was used during this project as a reviewer and tutor:

- **Code review:** pointing out bugs in my drafts (wrong prototype, use of the forbidden libft, `size_t` used for the return of `read`, use-after-free, missing `'\0'`, infinite loop) and Norm errors.
- **Explanations:** `static` variables, `size_t` vs `ssize_t`, pointer arithmetic, and step-by-step traces of the algorithm.
- **Code:** the AI proposed or corrected parts of the helper functions (`read_join`, `ft_strjoin`, `ft_substr`), and the refactor that replaced `extract_line`/`keep_rest` with a single `ft_substr` to respect the function limits. The bonus file was adapted from the mandatory part.
- **Testing:** writing test programs (different `BUFFER_SIZE` values, stdin, pipes, invalid file descriptors, `read`/`malloc` failure simulation, Valgrind and norminette checks).

Every part of the code was reviewed, tested and studied by me, and I can explain how it works.
