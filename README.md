# Systems Programming Exercises

Exercises in C and x86-64 assembly on Linux.

| Folder | What it does | Keywords |
|---|---|---|
| [01-processes](01-processes/) | Child processes running a tournament and a directory sync | `fork`, `exec`, `wait`, `dup2` |
| [02-filesystem](02-filesystem/) | Directory backup and a request-driven file editor | hard and symbolic links, `lseek`, file descriptors |
| [03-signals](03-signals/) | Blocking and inspecting pending signals | `sigaction`, `sigprocmask`, `sigpending` |
| [04-cpu-scheduler](04-cpu-scheduler/) | CPU-scheduling simulation with signals | `kill`, `alarm`, `waitpid` |
| [05-assembly-x86-64](05-assembly-x86-64/) | Guessing game and string functions in assembly | stack frames, calling convention |
| [06-c-memory](06-c-memory/) | Company/project manager | pointers, linked lists, `calloc`, `realloc`, `free` |
| [07-cache-simulator](07-cache-simulator/) | Set-associative LFU cache | bit operations, sets, lines, blocks, hit/miss |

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
- `ex_5.c`: off-by-one in the project limit.
- `Focus-Mode.c`: end of input no longer reads an uninitialized buffer.
- `main.s`: bounded the `scanf` for the easy-mode answer.
- `func_select.s`: zero-extend the two indices read by `scanf`.
- `pstring.s`: `pstrcat` now null-terminates the result.

## Known limitations

- `pstrijcpy` compares bytes as signed, so it assumes ASCII indices and lengths below 128.
- `main.s` does not set an exit status.
- Round Robin children call `exit`, so redirected output is repeated unless stdout is line buffered (`stdbuf -oL`).
- Round Robin has a startup race: a `SIGUSR1` delivered before the child reaches `pause` is lost.
- Most programs assume well-formed input.

## Sample output

### 01-processes

```
The gods have spoken, the winner of the tournament is Spartacus!

File notes.txt is newer in source. Updating...
New file found: report.txt
File same.txt is identical. Skipping...
Synchronization complete.
```

### 02-filesystem

```
$ file_processor data.txt requests.txt
$ cat read_results.txt data.txt
Hello
Hello_Linux_
Hello_Linux_SystemsWorld
```

### 03-signals

```
 - Email notification is waiting.
[Outcome:] The TA announced: Everyone get 100 on the exercise!
 - You have a reminder to pick up your delivery.
[Outcome:] You picked it up just in time.
```

### 04-cpu-scheduler

```
>> Scheduler Mode : Round Robin
0 → 2: P1 Running sample compile.
2 → 4: P2 Running sample test run.
4 → 5: P3 Running sample backup.
5 → 6: P1 Running sample compile.
6 → 9: Idle.
9 → 11: P4 Running sample report.
   Total Turnaround Time : 11 time units
```

### 05-assembly-x86-64

```
$ printf 'Hello World\n33\n' | run_pstring
length: 5, string: hELLO
length: 5, string: wORLD
```

### 06-c-memory

```
Project: Kernel
Workers in this project:
- Alice
- Bob
Features of the project:
paging
```

### 07-cache-simulator

```
read offset  0 ->  0  miss
read offset  1 ->  1  hit
read offset  2 ->  2  hit
read offset  8 ->  8  miss
...
hits: 5, misses: 5
```
