# Signals

`Focus-Mode.c` blocks three signals with `sigprocmask` during a round, then uses `sigpending` to report what arrived. Handlers are installed with `sigaction`.

It has no `main` of its own; it is run through `../04-cpu-scheduler/ex3.c`:

```
build/ex3 Focus-Mode <rounds> <inputs-per-round>
```

## Sample output (excerpt)

```
 - Email notification is waiting.
[Outcome:] The TA announced: Everyone get 100 on the exercise!
 - You have a reminder to pick up your delivery.
[Outcome:] You picked it up just in time.
```
