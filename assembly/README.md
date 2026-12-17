# x86-64 assembly

AT&T syntax, linked with `gcc -no-pie`.

- `guessing_game.s`: a number guessing game (stack frame, calls into libc, global data).
- `pstring.s`: `pstrlen`, `swapCase`, `pstrijcpy`, `pstrcat` on length-prefixed strings.
- `func_select.s`: `run_func`, which dispatches on an option number (31, 33, 34, 37) following the System V calling convention for arguments.
- `run_pstring.c`: a small C driver added for this repository so the assembly can be run.

## Sample output (excerpt)

```
$ printf 'Hello World\n33\n' | run_pstring
length: 5, string: hELLO
length: 5, string: wORLD
```
