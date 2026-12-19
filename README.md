*This project has been created as part of the 42 curriculum by hui-tinl.*

# get_next_line

## Description

The **get_next_line** project is part of the 42 curriculum. Its goal is to develop a function in C that reads and returns a file one line at a time.

The function `get_next_line()` reads from a file descriptor and returns the next line whenever it is called. A returned line includes the newline character (`\n`) if one is present. When the end of the file is reached, the function returns the remaining characters, if any, before eventually returning `NULL`.

This project focuses on developing a deeper understanding of:

- File descriptors and the `read()` system call.
- Static variables and persistent data between function calls.
- Dynamic memory allocation using `malloc()` and `free()`.
- String manipulation and memory management.
- Buffer management and efficient memory allocation.
- Handling end-of-file conditions and reading errors.

### Implementation Overview

The implementation uses a dynamically growing stash to store characters read from the file descriptor.

The stash keeps track of three important values:

- `data`: Pointer to the allocated memory containing the stored characters.
- `len`: Number of characters currently stored.
- `capacity`: Total allocated memory available.

When additional space is required, the stash allocation is doubled until it can accommodate the incoming data. This reduces repeated memory allocations and copying when reading large amounts of data.

The implementation follows these general steps:

1. Allocate a temporary buffer for reading.
2. Read data from the file descriptor.
3. Append the newly read data to the stash.
4. Increase the stash capacity when necessary.
5. Stop reading when a newline character or end-of-file is encountered.
6. Extract and return the next line.
7. Preserve the remaining data for the next function call.
8. Free allocated memory when it is no longer required.

## Instructions

### Compilation

The project is written in C and uses the standard Unix system calls `read()`, `malloc()` and `free()`.

To compile the project, include the source files and header file:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

`BUFFER_SIZE` determines the number of bytes read during each call to `read()`. It can be changed during compilation.

For example:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Execution

The function accepts a file descriptor as its argument:

```c
char *get_next_line(int fd);
```

Example usage:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;
	int		line_num;

	fd = open("example.txt", O_RDONLY);
	if (fd < 0)
	{
		perror("Error opening file");
		return (1);
	}
	line_num = 1;
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("[%d] %s", line_num, line);
		if (line[0] == '\0' || line[ft_strlen(line) - 1] != '\n')
			printf("\n");
		free(line);
		line_num++;
	}
	close(fd);
	return (0);
}
```

Compile and execute the program:

```bash
./gnl
```

Each successful call to `get_next_line()` returns a dynamically allocated string. The caller is responsible for freeing the returned line after use.

## Resources

### Documentation and References

The following resources were used to understand the concepts and requirements involved in this project:

- **42 get_next_line Subject** – Project requirements, constraints and expected behaviour.
- **Linux Manual – read(2)** – Documentation on reading data from file descriptors.
  https://man7.org/linux/man-pages/man2/read.2.html
- **Linux Manual – malloc(3)** – Documentation on dynamic memory allocation and deallocation.
  https://man7.org/linux/man-pages/man3/malloc.3.html
- **Linux Manual – free(3)** – Documentation on releasing dynamically allocated memory.
  https://man7.org/linux/man-pages/man3/free.3.html
- **C Programming Language Reference** – General reference for pointers, strings, structures and memory management.
  https://en.cppreference.com/w/c

### AI Usage

AI tools, including ChatGPT, were used as learning and debugging assistance throughout the development of this project.

The main areas where AI assistance was used include:

- **Conceptual understanding:** Explaining file descriptors, static variables, buffer management and dynamic memory allocation.
- **Implementation guidance:** Discussing different approaches to maintaining the stash and extracting lines.
- **Performance optimisation:** Understanding the performance limitations of repeatedly reallocating and copying the entire stash, and exploring a dynamically growing allocation strategy using capacity doubling.
- **Debugging:** Reviewing code, identifying potential memory-management issues, and understanding problems involving pointers, null terminators and memory leaks.
- **Code review:** Checking the logic of helper functions and discussing ways to satisfy the 42 Norminette restrictions, including the maximum number of functions and lines per function.

AI was used as a supplementary learning tool to explain concepts, review implementation decisions and assist with debugging. The implementation and final integration were carried out as part of my own learning process.
