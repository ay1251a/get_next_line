*This project has been created as part of the 42 curriculum by ael-asso.*

# get_next_line

**-Description:**

Get Next Line is a C project that implements a function to read a file descriptor line by line, returning each line (including the terminating `\n`, unless EOF is reached without one) on successive calls. The goal of this project is to:

- Understand and apply `static` variables to preserve state across function calls
- Practice dynamic memory management (`malloc`, `free`) without memory leaks
- Understand how the `read()` system call works and handle partial reads or varying `BUFFER_SIZE` values
- Handle multiple file descriptors simultaneously in the bonus part

---

**-Instructions:**

### Compilation

Compile the mandatory files alongside your test `main.c` using `cc` with `-Wall`, `-Wextra`, `-Werror`, and an optional `-D BUFFER_SIZE=n` flag (defaults to `42` if omitted):

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

For the bonus part:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line_bonus.c get_next_line_utils_bonus.c
```

### Execution

Run the compiled program with your test files or standard input:

```bash
./a.out
```

---

**-Resources:**

- YouTube tutorial: https://youtu.be/jT9N8gY36Os?si=lB2YGKipjUTMV9Co (general idea about the path of the algorithm and basic info about `open`, `read`, and `static` variables)
- Documentation: https://www.geeksforgeeks.org/c/input-output-system-calls-c-create-open-close-read-write/ (understanding file descriptors and system calls)
- Peer-to-peer learning (discussing edge cases such as closed file descriptors, buffer sizes, and bonus multi-fd tracking)
- AI Usage: Used as a learning aid to understand edge-case behavior (such as closed file descriptors and error cleanup) and verify 42 Norm compliance.

---

**-Algorithm Explanation & Justification:**

Instead of concatenating and reallocating a single growing string after every `read()` call (which causes repeated copying on large lines with small buffer sizes), this implementation stores unread bytes in a **linked list of chunks (`t_chunk`)** managed with `head` and `tail` pointers. Each chunk holds its read buffer (`data`), byte count (`len`), current read offset (`pos`), and a pointer to the `next` chunk.

On each call to `get_next_line(int fd)`:

1. **Validation & Leftover Check:** The file descriptor and `BUFFER_SIZE` are checked, and `line_length` scans existing queued chunks starting from `head->pos` to see if a `\n` is already buffered.
2. **Chunked Reading (`read_chunk` & `append_chunk`):** While no newline is found and EOF has not been reached, `read()` fills a temporary buffer of size `BUFFER_SIZE`. Each positive read creates a new `t_chunk` and appends it to `tail` in $O(1)$ time, stopping as soon as `\n` is read so the whole file is never read unnecessarily.
3. **Line Extraction & Cleanup (`extract_line` & `remove_chunk`):** Once a newline or EOF is reached, `line_length` gives the exact size of the line. A single string of `len + 1` bytes is allocated and filled across chunks by advancing `pos`. Any chunk whose `pos == len` is immediately freed via `remove_chunk`, leaving unread bytes after `\n` ready for the next call. On read or allocation error, all remaining chunks are freed and `NULL` is returned.

For the **bonus part**, a single static linked list of `t_fd_state` nodes tracks each active file descriptor's own `head`, `tail`, and `eof` flag independently, freeing a descriptor's state as soon as it reaches EOF or encounters an error.