# Processes

- `tournament.c` forks four children, each `exec`s `gladiator` (`gladiator.c`), and the parent reports the last one to exit. The winner depends on process scheduling.
- `file_sync.c` synchronizes one directory into another by running `mkdir`, `diff` and `cp` in child processes (`fork`, `exec`, `wait`, `dup2`).

Gladiator input files (`samples/G1.txt` ... `G4.txt`, sample data): `health, attack, opponent1, opponent2, opponent3`.

## Sample output (excerpt)

```
The gods have spoken, the winner of the tournament is Spartacus!

File notes.txt is newer in source. Updating...
New file found: report.txt
File same.txt is identical. Skipping...
Synchronization complete.
```
