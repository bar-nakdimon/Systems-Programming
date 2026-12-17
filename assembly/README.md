# x86-64 Assembly

Hand-written assembly in AT&T syntax, linked with `gcc`.

## Programs

| File | What it does |
|---|---|
| `pstring.s` | `pstrlen`, `swapCase`, `pstrijcpy` and `pstrcat` on length-prefixed strings |
| `func_select.s` | `run_func`: dispatches to the string functions by option (31, 33, 34, 37) |
| `run_pstring.c` | C driver: reads two strings and an option |
| `guessing_game.s` | Seeded number guessing game with an easy mode and double-or-nothing |

## Run

```sh
make
build/run_pstring < assembly/samples/pstring_33.txt
build/guessing_game
```

## Example

Input `Hello World 33` (swap case):

```text
length: 5, string: hELLO
length: 5, string: wORLD
```

## Notes

`pstrijcpy` expects indices and lengths below 128.
