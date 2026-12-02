*This project has been created as part of the 42 curriculum by abbensli.*

# Get Next Line

## Description

**Get Next Line** is a foundational C programming project at 42 aimed at implementing a function (`char *get_next_line(int fd)`) capable of reading and returning a single line from a given file descriptor, one call at a time.

The primary goal of this project is to master file manipulation using low-level system calls (`read`) and to understand the lifecycle, scope, and utility of **static variables** in C. Calling `get_next_line()` in a loop allows reading an entire text file—or standard input—line by line, preserving the terminating `\n` character (unless the end of file is reached without a trailing newline).

---

## Instructions

### Prerequisites
* A C compiler (`cc`, `gcc`, or `clang`)
* Standard C libraries (`stdlib.h`, `unistd.h`, `stddef.h`)

### Compilation
This project does not require a `Makefile` and is compiled directly alongside your test program (`main.c`). You can define the buffer size at compile time using the `-D BUFFER_SIZE=n` flag. If omitted, `BUFFER_SIZE` defaults to `42` as defined in `get_next_line.h`.

**Compile with a custom buffer size:**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

**Compile with the default buffer size:**
```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Usage Example
Create a `main.c` file to test reading from a file:
```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```
Run the compiled executable:
```bash
./gnl
```

---

## Algorithm & Technical Choices

Because `read()` reads an arbitrary number of bytes (`BUFFER_SIZE`) rather than stopping at newline characters, a single `read()` call might retrieve only part of a line, an exact line, or multiple lines at once.

To handle this efficiently without losing unread data between function calls, this implementation uses a **Persistent Remainder (Leftover Buffer) Algorithm** broken down into four distinct stages:

1. **State Persistence (`static char *leftover`):**
   A single `static` pointer retains any excess characters read beyond the first `\n` across consecutive calls to `get_next_line()`.
2. **Incremental Accumulation (`fill_leftover` & `ft_join_free`):**
   The function checks if `leftover` already contains a `\n` using `has_newline()`. If not, it allocates a temporary buffer of size `BUFFER_SIZE + 1` and reads chunks from `fd` in a loop, dynamically concatenating each chunk onto `leftover` and immediately freeing the old string (`ft_join_free`). Reading stops the moment a `\n` is encountered or `EOF` (`bytes_read == 0`) is reached—ensuring we read as little as possible per call.
3. **Line Extraction (`extract_line`):**
   Once `leftover` contains a complete line (or all remaining bytes before `EOF`), `line_len()` calculates the exact length up to and including `\n`. A new string of exact size is allocated and returned to the caller.
4. **Buffer Trimming (`trim_leftover`):**
   After extracting the line, `remain_len()` determines how many characters remain after the newline. If characters remain, a fresh string is allocated for the leftover bytes and the previous `leftover` buffer is freed. If nothing remains (`new_len == 0`), `leftover` is freed and reset to `NULL` to guarantee zero memory leaks at `EOF`.

### Justification
* **Memory Safety:** Every dynamic allocation (`malloc`) has a clear ownership lifecycle. Intermediate buffers are freed immediately upon concatenation or trimming, and error states (`read() < 0` or allocation failures) safely free allocated memory before returning `NULL`.
* **Scalability across Buffer Sizes:** Whether `BUFFER_SIZE` is `1` (requiring many small concatenations) or `10000000` (reading an entire file in one call and slicing it over subsequent calls), the algorithm behaves deterministically without fixed-size stack arrays.

---

## Resources

### Documentation & References
* **Linux Manual Pages:** `man 2 read`, `man 3 malloc`, `man 3 free`
* **C Static Storage Duration:** [cppreference.com - Storage-class specifiers](https://en.cppreference.com/w/c/language/storage_duration)
* **File Descriptors & System I/O:** *The Linux Programming Interface* by Michael Kerrisk (Chapter 4: File I/O: The Universal I/O Model)

### AI Usage Disclosure
In accordance with the 42 AI guidelines, AI tools were utilized strictly as a support aid during this project:
* **Documentation Formatting:** Assisted in structuring and drafting this `README.md` file to ensure compliance with all subject requirements based on the completed source code.
* **Conceptual Review:** Used to verify edge cases regarding heap memory cleanup on `read()` failures and `EOF` transitions. All C code (`get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h`) was designed, written, and debugged manually by the author.
