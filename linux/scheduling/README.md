# Signals and CPU Scheduling

One program with two modes, both built on Unix signals.

## Modes

| File | What it does |
|---|---|
| `cpu_scheduler.c` | Simulates FCFS, SJF, Priority and Round Robin with one child process per job |
| `focus_mode.c` | Blocks notifications (signals) during a round and handles the pending ones afterwards |
| `main.c` | Command-line entry point |

## Run

```sh
make
build/scheduling CPU-Scheduler linux/scheduling/samples/processes.csv 2
build/scheduling Focus-Mode <rounds> <inputs-per-round>
```

CSV columns: `name,description,arrival,burst,priority`. Time units are real seconds.

## Example

Round Robin, time quantum 2:

```text
0 → 2: P1 Running sample compile.
2 → 4: P2 Running sample test run.
4 → 5: P3 Running sample backup.
5 → 6: P1 Running sample compile.
6 → 9: Idle.
9 → 11: P4 Running sample report.
```

## Notes

- When redirecting output, use `stdbuf -oL`, otherwise lines are repeated.
- Round Robin has a startup race: a signal sent before a child reaches `pause` is lost.
