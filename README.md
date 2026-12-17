# Systems Programming Exercises

Exercises in C and x86-64 assembly on Linux.

| Folder | What it does | Keywords |
|---|---|---|
| [linux/processes](linux/processes/) | Child processes running a tournament and a directory sync | `fork`, `exec`, `wait`, `dup2` |
| [linux/filesystem](linux/filesystem/) | Directory backup and a request-driven file editor | hard and symbolic links, `lseek`, file descriptors |
| [linux/scheduling](linux/scheduling/) | Signal blocking and a CPU-scheduling simulation | `sigaction`, `sigprocmask`, `sigpending`, `kill`, `alarm`, `waitpid` |
| [assembly](assembly/) | x86-64 guessing game and string functions | stack frames, calling convention |
| [c/company-manager](c/company-manager/) | Company/project manager | pointers, linked lists, `calloc`, `realloc`, `free` |
| [c/cache-simulator](c/cache-simulator/) | Set-associative LFU cache | bit operations, sets, lines, blocks, hit/miss |

## Build and run

Requires Linux on x86-64 with `gcc` and `make`; `make valgrind` also requires Valgrind.

```sh
make            # build everything into build/ (-Wall -Wextra -g)
make run        # run every program on its sample input
make test       # cache simulator tests
make valgrind   # the sample runs under Valgrind
make clean
```

## Changes made while preparing this repository

Added: the Makefile, the sample inputs, the assembly driver, and the cache simulator changes listed in its README. Fixed memory-safety issues:

- `file_processor.c`: bounded the read length and the inserted text to the buffer size.
- `company_manager.c`: off-by-one in the project limit.
- `focus_mode.c`: end of input no longer reads an uninitialized buffer.
- `guessing_game.s`: bounded the `scanf` for the easy-mode answer.
- `func_select.s`: zero-extend the two indices read by `scanf`.
- `pstring.s`: `pstrcat` now null-terminates the result.

## Known limitations

- `pstrijcpy` compares bytes as signed, so it assumes ASCII indices and lengths below 128.
- `guessing_game.s` does not set an exit status.
- Round Robin children call `exit`, so redirected output is repeated unless stdout is line buffered (`stdbuf -oL`).
- Round Robin has a startup race: a `SIGUSR1` delivered before the child reaches `pause` is lost.
- Most programs assume well-formed input.

Each folder has its own README with a description and sample output.
