# Systems Programming in C & x86-64

[![build](https://github.com/bar-nakdimon/Systems-Programming/actions/workflows/build.yml/badge.svg)](https://github.com/bar-nakdimon/Systems-Programming/actions/workflows/build.yml)
![C](https://img.shields.io/badge/language-C-00599C)
![Assembly](https://img.shields.io/badge/assembly-x86--64-6E4C13)
![Linux](https://img.shields.io/badge/platform-Linux-333333)

A collection of exercises exploring how programs work close to the machine: from registers, memory and caches to processes, files and signals.

## Topics

### Low level

| Project | What it is | Concepts |
|---|---|---|
| [Assembly](assembly/) | Length-prefixed string library and a guessing game | stack frames, calling convention, AT&T syntax |
| [Cache simulator](c/cache-simulator/) | Set-associative cache with LFU replacement | bit manipulation, sets, lines, blocks |
| [Company manager](c/company-manager/) | Interactive manager of workers and projects | pointers, linked lists, dynamic memory |

### Operating system

| Project | What it is | Concepts |
|---|---|---|
| [Processes](linux/processes/) | Process tournament and directory synchronization | `fork`, `exec`, `wait`, `dup2` |
| [Filesystem](linux/filesystem/) | Directory backup and request-driven file editing | hard and symbolic links, `lseek`, file descriptors |
| [Signals and scheduling](linux/scheduling/) | CPU scheduler simulation and a focus mode | `sigaction`, `sigprocmask`, `kill`, `alarm` |

## Quick start

Requires Linux on x86-64 with `gcc` and `make`.

```sh
make            # build everything into build/
make run        # run every program on its sample input
make test       # cache simulator tests
make valgrind   # sample runs under Valgrind (requires Valgrind)
make clean
```

## Layout

```text
.
├── assembly/            x86-64 assembly and a C driver
├── c/
│   ├── cache-simulator/
│   └── company-manager/
├── linux/
│   ├── filesystem/
│   ├── processes/
│   └── scheduling/
├── scripts/             runs all programs on their samples
└── Makefile
```
