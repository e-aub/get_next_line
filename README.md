*This project has been created as part of the 42 curriculum by ayouel-h.*

# get_next_line

## Description

The goal of this project is to learn how static variables keep state between function calls, and how to read from a file descriptor in fixed-size chunks.

`get_next_line(fd)` returns the next line read from `fd`, including the `\n`, or `NULL` when there is nothing left or an error occurs. It handles several fds at the same time with a single static variable, as the bonus requires.

## Instructions

Run this script from the repository root. It creates a test file and a `main.c`, then compiles and runs them:

```sh
printf 'first line\nsecond line\n\nlast line without newline' > test.txt

cat > main.c << 'EOF'
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

char	*get_next_line(int fd);

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("[%s]\n", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
EOF

cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
./gnl
```

For the bonus, compile `get_next_line_bonus.c get_next_line_utils_bonus.c` instead. `BUFFER_SIZE` defaults to 42 when not given.

## Algorithm

### Explanation

Each fd has its own node in a linked list kept in the static variable:

```
fd | buff | cap | start | size | next
```

`buff` holds the bytes read from `fd`. The ones not returned yet start at `start` and are `size` bytes long, and `cap` is the allocated size.

```
[ already returned | unread bytes | free space ]
0                start      start + size       cap
```

A call to `get_next_line`:

1. Finds the node for `fd` (or creates it) and moves it to the front of the list.
2. Scans the unread bytes for `\n`. If found, copies the line into a new string, moves `start` past it and returns it.
3. If not found, reads `BUFFER_SIZE` more bytes after the unread ones and continues the scan from where it stopped.
4. At end of file, returns the remaining bytes as the last line. If nothing remains or `read` fails, frees the node and returns `NULL`.

Before each `read`, if there is not enough room after the unread bytes:

- If they fit once moved to the start of the buffer, they are moved there and `start` becomes 0.
- Otherwise a bigger buffer is allocated (the larger of `cap + BUFFER_SIZE` and twice `size`), and only the unread bytes are copied into it. If that allocation fails, it retries with the minimum needed, `size + BUFFER_SIZE`.

### Justification

- **Linked list instead of an array:** the bonus needs to keep the leftover bytes of every fd between calls, in a single static variable. The first version used `static t_meta *table[MAX_FD]` with `MAX_FD` set to 1024 and returned `NULL` for any `fd >= MAX_FD`. That limit is arbitrary: the system decides the maximum fd and it can be raised (`ulimit -n`), so a valid fd like 2000 was refused, and the array always took space for 1024 pointers even when one fd was used. A linked list holds one node per fd in use, whatever its value, and frees it when the fd reaches end of file.
- **Moving the current node to the front:** a program usually calls `get_next_line` many times in a row on the same fd. With the node at the head, those calls find it at the first step instead of walking the list. It also means the node to free is always the head, so `free_meta` removes it without searching for the node before it.
- **`start` instead of shifting the bytes:** after a line is returned, the bytes behind it must be kept for the next calls. The first version kept the unread bytes at index 0 by shifting them to the front with `ft_memmove` after every returned line. One `read` can bring many lines at once, up to `BUFFER_SIZE` bytes, so each of those lines shifted almost the whole rest of the buffer: with a large `BUFFER_SIZE` and short lines, the same bytes were copied thousands of times. With `start`, returning a line only moves `start` forward. The bytes are shifted only when the next `read` needs room, once per refill instead of once per line.
- **Moving before growing:** the space before `start` is free once its bytes are returned, so it is reused before allocating a bigger buffer.
- **Doubling:** a line longer than the buffer forces it to grow. Growing by `BUFFER_SIZE` each time would copy the whole line on every `read`, which on a long line with a small `BUFFER_SIZE` means copying it again and again.

## Resources

- `man 2 read`, `man 2 open`, `man 2 close`
- *The Linux Programming Interface*
- Google searches on file descriptors, static variables and buffering

AI was used:

- To link the concepts I learned together and to check that my understanding was correct, verifying its answers against the man pages.
- For testing: running public testers and extra tests (memory leaks, forced `malloc` failures) on the whole project and reporting the bugs found.
- To discuss the buffer design used in `read_and_join` and `grow`.
- To format the code for the Norm, and to draft this README.
