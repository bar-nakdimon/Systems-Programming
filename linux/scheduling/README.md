# Signals and CPU scheduling

`cpu_scheduler.c` simulates FCFS, SJF, Priority and Round Robin, one child process per simulated process, coordinated with `kill`, `alarm`, `pause` and `waitpid`. Time units are real seconds.

```
build/scheduling CPU-Scheduler <processes.csv> <time-quantum>
```

CSV columns: `name,description,arrival,burst,priority` (`samples/processes.csv` is sample data).

When redirecting output, run it with `stdbuf -oL` (see Known limitations in the root README).

## Focus mode

`focus_mode.c` blocks three signals with `sigprocmask` during a round, then uses `sigpending` to report what arrived. Handlers are installed with `sigaction`.

```
build/scheduling Focus-Mode <rounds> <inputs-per-round>
```

## Sample output (excerpt)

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
