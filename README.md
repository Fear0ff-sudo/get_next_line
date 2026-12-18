*This project has been created as part of the 42 curriculum by amanet.*

# Description

Like the subject says, this project is pretty straightforward: it is about programming a function that returns a line read from a file descriptor. While reading a file line by line is very useful in C programming, it takes some time to understand how to do it properly because you have to manage memory dynamically and keep track of what was already read using a **static variable**. Calling `get_next_line()` in a loop allows you to read a text file (or the standard input) one line at a time, returning each line including its terminating `\n` character (except if the end of the file is reached without one).

Exemple : `char *line = get_next_line(fd);` (with a file containing `"Hello 42!\nWorld"`)

Output  : *`line` will contain `"Hello 42!\n"` on the first call, `"World"` on the second call, and `NULL` on the third call.*

## Detailed description

* **Prototype**: `char *get_next_line(int fd);`
* **Parameter**: `fd` — the file descriptor to read from (can be a regular file or standard input).
* **Files**: `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h`
* **Allowed functions**: `read`, `malloc`, `free`
* **Forbidden**: `libft`, `lseek()`, and global variables.
* **Buffer size**: The read chunk size is defined using the `-D BUFFER_SIZE=n` compiler flag (and a default value is defined in the header if compiled without it).



## Bonus detailed description

* Uses **only one static variable** to manage the reading state.
* Handles **multiple file descriptors** at the same time (e.g., reading from fd 3, then fd 4, then fd 5, and back to fd 3) without losing track of the reading state of each file descriptor.
* **Files**: `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h`.



## Return Value

`get_next_line` will return the line that was read (including `\n` when present), or `NULL` if there is nothing else to read or if an error occurred.

# Instructions

To compile this project, use a C compiler like **cc** or **gcc** with the required flags and the files that you want to compile:

* Mandatory: `cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c`
* Bonus: `cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c`

You can change the value of `BUFFER_SIZE` to any positive number, or omit the `-D BUFFER_SIZE=42` flag to use the default value defined in `get_next_line.h`.

# Resources

Here are some resources that could help if you are new to this:

* [https://www.geeksforgeeks.org/static-variables-in-c/](https://www.geeksforgeeks.org/static-variables-in-c/)
* [https://man7.org/linux/man-pages/man2/read.2.html](https://man7.org/linux/man-pages/man2/read.2.html)
* [https://man7.org/linux/man-pages/man3/malloc.3.html](https://man7.org/linux/man-pages/man3/malloc.3.html)

Here is my github, especially the project page. You can follow the development and all the commits there:

* [https://github.com/Fear0ff-sudo/get_next_line](https://github.com/Fear0ff-sudo/get_next_line)

For most of the functions, you can use **man** to find the descriptions.

While **AI** helped a lot *learning* or *searching* some notions (and structuring this README), **none** of these project lines were written with **AI**.

# Detailed explanation of the chosen algorithm

To complete this task, the function relies on a **static variable** (a stash/buffer) that keeps leftover data between calls so nothing read from the file descriptor is lost.

1. **Read and accumulate**: It reads from `fd` in chunks of `BUFFER_SIZE` bytes using `read()` and appends each chunk to the static stash until either a newline character (`\n`) is found or the end of the file (`read()` returns `0`) is reached. This avoids reading the entire file at once.


2. **Extract the line**: Once a `\n` or EOF is encountered, it extracts and returns everything up to (and including) the `\n` as a newly allocated string.
3. **Update the stash**: It saves whatever remains after the `\n` back into the static variable for the next call to `get_next_line()`, freeing the old memory properly to avoid leaks. In the bonus part, an array of static strings indexed by `fd` is used so each file descriptor keeps its own independent stash.
