
*This project has been created as part of the 42 curriculum by nmoujahi.*
<h1 align="center">get_next_line</h1>

# Description

## Mandatory part

The get_next_line project is part of the 42 curriculum.

The goal is to write a function that reads a file
line by line.

The function returns one line at each call,
including the newline character when it exists.

The main challenge of this project is to manage memory efficiently without leaks while preserving the unread data between successive function calls using a **static variable**.

### Function Prototype

```c
char *get_next_line(int fd);
```

### Files

- get_next_line.c
- get_next_line_utils.c
- get_next_line.h

## Bonus part

* **Single Static Variable:** The entire state is managed using only one static variable.
* **Multiple File Descriptors:** The function can read from multiple file descriptors simultaneously without losing track of the reading state of each `fd` (e.g., reading from `fd 3`, then `fd 4`, then `fd 3` again).

### Function Prototype

```c
char *get_next_line(int fd);
```

### Files

- get_next_line_bonus.c
- get_next_line_utils_bonus.c
- get_next_line_bonus.h

# Instructions

## Mandatory part

### Compilation
Compile the project using:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c -o test
```

### Usage

```c
int fd;
char *line;

fd = open("test.txt", O_RDONLY);

while ((line = get_next_line(fd)) != NULL)
{
    printf("%s", line);
    free(line);
}

close(fd);
```

### BUFFER_SIZE

BUFFER_SIZE determines how many characters
are read by read() during each call.

Example:

```bash
cc -D BUFFER_SIZE=1 ...
cc -D BUFFER_SIZE=42 ...
cc -D BUFFER_SIZE=1000 ...
```
## Bonus part
### Compilation

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

*(Note: You can adjust `BUFFER_SIZE` to any positive integer, such as `1`, `42`, or `10000`.)*

### Execution & Usage
Include the header in your C file and call `get_next_line(fd)` in a loop until it returns `NULL`:

```c
#include "get_next_line_bonus.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd1 = open("file1.txt", O_RDONLY);
    int     fd2 = open("file2.txt", O_RDONLY);
    char    *line;

    line = get_next_line(fd1);
    printf("FD1: %s", line);
    free(line);

    line = get_next_line(fd2);
    printf("FD2: %s", line);
    free(line);

    close(fd1);
    close(fd2);
    return (0);
}
```
# Algorithm & Data Structure

## Mandatory Part
The mandatory implementation relies on a single static string (`static char *stash`) and follows a **Read, Accumulate, Extract, and Clean** cycle:

1. **Read & Accumulate:** On each call to `get_next_line(int fd)`, data is read in chunks of `BUFFER_SIZE` bytes into a temporary buffer and appended to `stash` until a newline character (`\n`) is found or End-Of-File (`EOF`) is reached.
2. **Extract Line:** Once a `\n` is detected (or `read()` returns `0` with leftover data), a new string containing all characters up to and including `\n` is allocated and returned.
3. **Clean Stash:** The returned characters are trimmed from `stash`, keeping only the remaining bytes after `\n` for the next call while freeing the previous memory block. If nothing remains, `stash` is freed and reset to `NULL`.

**Justification:**
* **I/O Efficiency:** Reading in chunks of `BUFFER_SIZE` minimizes expensive `read()` system calls compared to reading byte-by-byte.
* **Memory Safety:** Isolating line extraction from stash cleanup guarantees zero memory leaks and ensures only unread bytes persist between calls.

---

## Bonus Part
To handle multiple file descriptors simultaneously using **only one static variable**, the data structure is upgraded from a single pointer to a **static array of pointers** (`static char *stash[FD_MAX]`):

1. **Direct Indexing:** Each file descriptor `fd` acts as a direct index into the `stash` array (`stash[fd]`), isolating the unread buffer of every open file independently.
2. **Interleaved Reading:** When alternating calls between different descriptors (e.g., `fd 3`, then `fd 4`, then `fd 3`), each call reads, extracts, and updates only its corresponding index `stash[fd]` without overwriting or losing the state of other descriptors.

**Justification:**
* **$O(1)$ Lookup Time:** Indexing an array by `fd` provides immediate access to the right buffer in constant time, avoiding the traversal overhead of a linked list.
* **Strict Rule Compliance:** An array of pointers counts as a single static variable while keeping the implementation simple, readable, and easy to protect against invalid file descriptors (`fd < 0` or `fd >= FD_MAX`).


# Resources

* **Linux Manual Pages (`man`):** 
  * `man 2 read` – Understanding file reading and return values.
  * `man 3 malloc` & `man 3 free` – Dynamic memory allocation and leak prevention.
  * `man 2 open` & `man 2 close` – File descriptor management.
* **Static Variables in C:** [GeeksforGeeks – Static Variables in C](https://geeksforgeeks.org)
* **File Descriptors Explained:** [codequoi](https://www.codequoi.com/en/handling-a-file-by-its-descriptor-in-c/)

## AI usage:

AI was used as a learning assistant to understand static variables and file descriptors.


## Author

**Login:** [nmoujahi]

**School:** 1337 — 42 Network

**Project:** get_next_line

