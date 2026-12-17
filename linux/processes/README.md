# Processes

Creating and coordinating processes with `fork`, `exec`, `wait` and `dup2`.

## Programs

| File | What it does |
|---|---|
| `tournament.c` | Forks four gladiators and announces the last one to finish |
| `gladiator.c` | Reads its stats and opponents from a file and logs the fight |
| `file_sync.c` | Synchronizes two directories using `mkdir`, `diff` and `cp` child processes |

## Run

```sh
make run                                  # both programs on the samples
build/file_sync <source> <destination>
```

`tournament` expects `gladiator` and `G1.txt` ... `G4.txt` in the current directory. File format: `health, attack, opponent1, opponent2, opponent3`.

## Example

```text
The gods have spoken, the winner of the tournament is Spartacus!
```

```text
File notes.txt is newer in source. Updating...
New file found: report.txt
File same.txt is identical. Skipping...
Synchronization complete.
```

The tournament winner depends on process scheduling.
