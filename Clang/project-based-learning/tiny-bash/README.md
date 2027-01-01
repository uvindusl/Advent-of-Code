This is just something to keep track what i am doing or am i going right path... Generated from AI... 


| stage | what i need to build | time (just to get a idea) |
| --- | --- | --- |
| basic cmd runner | Prompt loop, reading input (getline), splitting arguments (strtok), and running commands (fork, execvp, waitpid) | 2–4 hours |
| built-in commands | Adding exit and cd (chdir in the parent process, since a child process can't change the parent's directory) | 1–2 hours |
| I/O redirection | Supporting > and < (e.g., ls > out.txt) using open() and dup2() | 3–5 hours |
| pipes | Supporting cmd1 \| cmd2 (e.g., ls \| grep .c) using pipe() and coordinating two child processes | 4–6 hours |
| polish (optional) | Handling Ctrl+C with sigaction (so it kills the running command, not your shell) and parsing quoted strings like echo "hello world" | 1–2 days |


### what am i excepted to learn from this.
- first i need learn about how to properly structrue C project.
- what is this header files does.
- what is Makefiles (idk something automation stuff).
- finally improve my c knowladge.
