
# Mini Linux Shell — Step-by-Step Build Guide

A hands-on roadmap for building a custom Linux shell in C from scratch while learning project structure, header files, Makefiles, and core systems programming concepts.

> **Compiler rule:** Compile every step with `-Wall -Wextra -g -fsanitize=address` so warnings and memory leaks get caught immediately.

---

## Project Structure

```text
my-shell/
├── Makefile
├── include/
│   ├── parser.h
│   ├── executor.h
│   └── builtins.h
└── src/
    ├── main.c       # Prompt loop (reads input, coordinates everything)
    ├── parser.c     # Splits raw text into tokens (char **args)
    ├── executor.c   # fork(), execvp(), waitpid(), pipes, redirection
    └── builtins.c   # cd, exit, history
```

## Starter `Makefile`

*(Note: Indented lines under targets **must** use a real `Tab` character, not spaces.)*

```makefile
CC = gcc
CFLAGS = -Wall -Wextra -g -fsanitize=address -Iinclude
TARGET = mysh
SRCS = src/main.c src/parser.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
```

---

## Build Steps

### Step 1: Project Skeleton, Makefile & Prompt Loop
- **Goal:** Create your folder structure (`include/`, `src/`, `Makefile`) and a loop that prints `mysh> `, reads a line of input, and echoes it back.
- **What to use:**
  - `Makefile` with `CC`, `CFLAGS`, and `clean` target.
  - Header guards (`#ifndef`, `#define`, `#endif`) in `include/parser.h`.
  - `getline()` to read a full line of unknown length from `stdin` (remember to `free()` the buffer when done).
  - `static` on helper functions that should stay private to one `.c` file.
- **Read when needed (Beej's Guide to C):** Ch 17 (Multifile Projects), Ch 19.1–19.3 (Preprocessor), Ch 13 & 16 (`static`, `const`).
- **Checklist:**
  - [ ] `make && ./mysh` builds and opens your prompt
  - [ ] Echoes whatever you type
  - [ ] Exits cleanly on `Ctrl+D` (`EOF`) with zero AddressSanitizer leaks

---

### Step 2: Command Parser (`src/parser.c`)
- **Goal:** Split a raw string like `"ls -la /tmp\n"` into a `NULL`-terminated array of strings (`char **args`).
- **What to use:**
  - `strtok()` (splitting on `" \t\r\n"`) to extract each word.
  - `malloc()` and `realloc()` to store the pointers in a `char **args` array, ending with `args[count] = NULL`.
- **Read when needed:** Ch 23.1 & 23.3 (Pointers to Pointers & `NULL`), Ch 18.1 (`argv` structure).
- **Checklist:**
  - [ ] Typing `echo hello world` prints each token (`args[0] = "echo"`, `args[1] = "hello"`, `args[2] = "world"`)
  - [ ] Handles empty lines or whitespace-only input without crashing
  - [ ] Frees `args` cleanly after each line

---

### Step 3: Run External Commands (`src/executor.c`)
- **Goal:** Execute real Linux commands (`ls`, `pwd`, `cat`, `gcc`) from your shell.
- **What to use:**
  - `fork()` to spawn a child process.
  - `execvp(args[0], args)` inside the child to replace it with the requested program.
  - `perror()` + `exit(1)` if `execvp()` fails (e.g., command not found).
  - `waitpid()` inside the parent so your shell waits for the command to finish before printing `mysh> ` again.
- **Read when needed:** Ch 18.2 (Exit Status), Ch 28.1–28.2 (`exit()`).
- **Checklist:**
  - [ ] Running `ls -la` prints the real directory listing
  - [ ] Invalid commands print an error message and return to `mysh> `
  - [ ] Prompt waits for the command to finish before reappearing

---

### Step 4: Built-in Commands (`src/builtins.c`)
- **Goal:** Add `cd`, `exit [code]`, and `history`. (`cd` and `exit` *must* run in the parent process—a child process can't change the parent's directory.)
- **What to use:**
  - `enum` (e.g., `BUILTIN_NONE`, `BUILTIN_CD`, `BUILTIN_EXIT`, `BUILTIN_HISTORY`) to classify commands.
  - `chdir()` and `getenv("HOME")` (for bare `cd` with no arguments).
  - `strtol()` to parse an optional exit code like `exit 42`.
  - A self-referential `struct` (linked list) to store each command for `history`, freed on exit.
- **Read when needed:** Ch 22 (`enum`), Ch 15.1.2 (String to Numeric), Ch 18.3 (Environment Variables), Ch 20.3 & 35 (Self-referential structs).
- **Checklist:**
  - [ ] `cd ..` and bare `cd` change your actual working directory
  - [ ] `history` prints previous commands
  - [ ] `exit 42` returns status `42` (verify with `echo $?` in your real terminal)

---

### Step 5: I/O Redirection (`>` and `<`)
- **Goal:** Support `ls > out.txt` (write stdout to file) and `wc -l < out.txt` (read stdin from file).
- **What to use:**
  - Detect `>` or `<` in `args`, grab the filename next to it, and remove both from `args` before calling `execvp()`.
  - `open()` with bitwise flags (`O_WRONLY | O_CREAT | O_TRUNC` for `>`, `O_RDONLY` for `<`).
  - `dup2(fd, STDOUT_FILENO)` or `dup2(fd, STDIN_FILENO)` inside the child process, then `close(fd)`.
- **Read when needed:** Ch 24 (Bitwise OR `|` for flags).
- **Checklist:**
  - [ ] `ls > files.txt` writes output into `files.txt` instead of the terminal
  - [ ] `wc -l < files.txt` reads input from `files.txt`

---

### Step 6: Pipes (`cmd1 | cmd2`)
- **Goal:** Connect the output of one command into the input of another (`ls | grep .c`).
- **What to use:**
  - `pipe(pipefd)` to create a read end (`pipefd[0]`) and write end (`pipefd[1]`).
  - Two `fork()` calls: Child 1 redirects `STDOUT_FILENO` to `pipefd[1]`; Child 2 redirects `STDIN_FILENO` to `pipefd[0]`.
  - `close()` **both** ends of the pipe in the parent and the unused ends in both children (forgetting one will cause Child 2 to hang waiting for `EOF`).
  - `waitpid()` for both children.
- **Checklist:**
  - [ ] `ls -la | grep Makefile` prints the matching line
  - [ ] Immediately returns to `mysh> ` without hanging

---

### Step 7: Signals, Cleanup & Custom Prompt
- **Goal:** Prevent `Ctrl+C` from killing your shell, clean up error paths, and upgrade your prompt with colors, a timestamp, and a debug logger.
- **What to use:**
  - `sigaction()` to ignore/catch `SIGINT` in the shell while restoring default `SIGINT` behavior in child processes.
  - `goto cleanup;` in functions that allocate multiple resources so every error path frees memory in one place.
  - ANSI escape codes (`\x1b[32m` for green, `\x1b[0m` to reset) for your prompt.
  - `time()`, `localtime()`, and `strftime()` to show `[HH:MM]` in your prompt.
  - `va_list` (`<stdarg.h>`) to write a tiny `log_debug(const char *fmt, ...)` function controlled by a `#ifdef DEBUG` macro.
- **Read when needed:** Ch 29 (Signal Handling), Ch 31.5 (`goto` cleanup), Ch 21 (Escape Sequences), Ch 25 (Variadic Functions), Ch 38 (Date/Time).
- **Checklist:**
  - [ ] Pressing `Ctrl+C` during `sleep 10` cancels `sleep` and returns to your prompt
  - [ ] Prompt displays color and `[HH:MM]` timestamp
  - [ ] Zero AddressSanitizer leaks when typing `exit`
