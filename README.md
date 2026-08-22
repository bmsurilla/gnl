*This project has been created as part of the 42 curriculum by bsurilla.*

# get_next_line

## Description

get_next_line is a 42 project whose goal is to implement a function that reads and returns one line at a time from a file descriptor.

The function has the following prototype:

```c
char	*get_next_line(int fd);
```

Each call to `get_next_line()` returns the next available line. A returned line includes the terminating newline character (`\n`) when one exists. If the end of the file is reached without a final newline, the remaining characters are returned as the last line.

When there is nothing left to read, or when an error occurs, the function returns `NULL`.

The project introduced me to:
- file descriptors and `read()`
- static variables
- dynamic memory allocation
- memory ownership and cleanup
- working with buffers
- preserving data between function calls

## Instructions

The mandatory project consists of:

```text
get_next_line.c
get_next_line_utils.c
get_next_line.h
```

`BUFFER_SIZE` determines how many bytes `read()` attempts to read at a time.

My header provides a default value, so the files can be compiled without defining one manually.

For testing, a different buffer size can be supplied during compilation:

```bash
cc main.c get_next_line.c get_next_line_utils.c \
-Wall -Wextra -Werror -D BUFFER_SIZE=3
```

For example:

```c
#include <fcntl.h>
#include <unistd.h>  
#include <stdio.h>  
#include <stdlib.h> 
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

The function can also read from standard input by using file descriptor `0`.

## Algorithm

The main challenge of `get_next_line` is that a single call to `read()` does not necessarily correspond to one line.

A read may stop before a newline:

```text
"Hel"
```

or it may contain a newline together with part of the next line:

```text
"lo\nWor"
```

Because of this, my implementation separates the data into three main roles:

- `tmp_buffer` is temporary storage used by `read()`.
- `parked_buffer` stores data that has been read but has not yet been returned. It is static so that leftover data survives between calls to `get_next_line()`.
- `line` contains the line returned by the current call.

The overall flow is:

```text
                    get_next_line(fd)
                           │
                           ▼
              ┌────────────────────────┐
              │ Do I already have      │
              │ parked leftovers?      │
              └───────────┬────────────┘
                          │
                          ▼
               ┌───────────────────┐
               │     READ LOOP     │
               │                   │
               │ read into buffer  │
               │        ↓          │
               │ append to parked  │
               │        ↓          │
               │     '\n' ?        │
               │    no │ yes       │
               │    ↖  │  └──────► STOP
               └───────┘
                          │
                          ▼
             parked_buffer might now be:
                    "Hola\nsoy"
                          │
               ┌──────────┴──────────┐
               ▼                     ▼
         current_line()           leftover()
               │                     │
               ▼                     ▼
           "Hola\n"                "soy"
               │                     │
               │                     └── stays STATIC
               │                         for next call
               ▼
          RETURN "Hola\n"
```

### 1. Reading

`read_until()` repeatedly calls `read()` using `tmp_buffer`.

After each successful read, the new data is appended to `parked_buffer`.

Reading stops when:
- a newline has been collected,
- `read()` reaches EOF,
- or an error occurs.

The temporary buffer is only needed during this phase, so `read_until()` is responsible for freeing it.

### 2. Extracting the current line

Once enough data has been collected, `current_line()` creates a new allocation containing the part of `parked_buffer` that should be returned.

If a newline exists, the returned string includes it.

For example:

```text
parked_buffer = "Hola\nsoy"
line          = "Hola\n"
```

If EOF is reached before a newline, all remaining characters form the final line.

### 3. Preserving leftovers

Anything after the returned line must remain available for the next call.

For example:

```text
before:
parked_buffer = "Hola\nsoy"

returned:
line = "Hola\n"

after:
parked_buffer = "soy"
```

The old parked allocation is freed and replaced with the newly allocated leftover string.

Because `parked_buffer` is static, `"soy"` is still available when `get_next_line()` is called again.

### 4. Memory ownership

Memory ownership was an important part of the implementation.

```text
tmp_buffer
    → temporary read storage
    → freed after the reading phase

parked_buffer
    → stores unread/leftover data
    → managed internally by get_next_line

line
    → allocated by get_next_line
    → ownership is passed to the caller
    → caller must free it
```

This design was chosen because it keeps the responsibilities of the different allocations clear while allowing data to survive between calls without reading the entire file at once.

## Resources

### Documentation and references

- Linux manual page for `read()`:
  ```bash
  man 2 read
  ```

- Linux manual page for `malloc()`:
  ```bash
  man 3 malloc
  ```

- Linux manual page for `free()`:
  ```bash
  man 3 free
  ```

- 42 get_next_line subject
- https://42-cursus.gitbook.io/guide/1-rank-01/get_next_line

### AI usage

I used ChatGPT as a learning and debugging assistant during this project.

AI was mainly used to:
- help visualize how `read()`, the temporary buffer, and the static parked buffer interact;
- ask guiding questions while I designed the individual functions;
- explain memory ownership, static variables, pointers, and double pointers;
- review code I had written and point out possible memory-management or control-flow problems;
- create the visual representation of the algorithm included in this README;
- help design edge-case tests and interpret Valgrind output;
- help structure and review this README against the project requirements.

The implementation itself was written incrementally while reasoning through the behavior of each part. AI suggestions were reviewed, tested, and corrected when necessary rather than being used as a substitute for understanding the code.