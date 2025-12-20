
# get_next_line

The **get_next_line** project consists of implementing a function in C capable of reading a complete line from a file descriptor at each call, without losing data between successive executions.

---

## Objective

The objective of this project is to implement the `get_next_line` function, which allows reading from a file or standard input line by line.  
This project reinforces important C programming concepts, such as:

- File reading using `read`
- Dynamic memory management
- Use of static variables
- String manipulation
- Flow control and error handling

---

## Function Prototype

```c
char *get_next_line(int fd);
````

### Parameter

* `fd`: file descriptor from which the reading will be performed.

### Return Value

* A string containing the next line read, including the `\n` character if it exists.
* `NULL` in case of an error or when there are no more lines to read.

---

## General Behavior

The function reads from the file descriptor in blocks of size `BUFFER_SIZE`.
The read data is stored in a static variable to preserve unused content between function calls.

The process works as follows:

1. Read from the file descriptor until a `\n` character is found or end-of-file is reached.
2. Append the read data to the stored content.
3. Extract the complete line to be returned.
4. Store the remaining content for the next function call.
5. Return the extracted line.

Each function call returns exactly one line.

---

## Bonus Part

The bonus version of the project supports reading from multiple file descriptors simultaneously.

This is achieved by:

* Using a static array of pointers, where each index corresponds to a file descriptor.
* Each file descriptor keeps its own remaining content between calls.

This allows alternating calls to `get_next_line` on different files without data loss.

---

## Compilation

### Mandatory Part

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c
```

### Bonus Part

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line_bonus.c get_next_line_utils_bonus.c
```

The value of `BUFFER_SIZE` can be changed as needed.

---

## Usage Example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    if (fd < 0)
        return (1);
    while ((line = get_next_line(fd)))
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

---

## Rules and Limitations

* Only the functions `read`, `malloc`, and `free` are used.
* There are no memory leaks.
* The function behavior depends on the value defined in `BUFFER_SIZE`.
* The function returns `NULL` at end-of-file or in case of an error.
* The code strictly follows **Norminette** rules.

---

## Author

Project developed by:

* **pgiacome**
