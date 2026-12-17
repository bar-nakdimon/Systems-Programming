# Cache Simulator

A set-associative cache. Each offset is split into tag, set index and block offset with bit operations, and a miss loads the whole block.

Replacement policy: **LFU**. Every access raises the line's frequency, and the least frequently used line in the set is evicted.

## Files

| File | What it does |
|---|---|
| `cache.c`, `cache.h` | `initialize_cache`, `read_byte`, `free_cache`, hit and miss counters |
| `main.c` | Sample access sequence |
| `test_cache.c` | Tests: hits within a block, LFU eviction, independent sets |

## Run

```sh
make
build/cache_sim
make test
```

## Example

```text
read offset  0 ->  0  miss
read offset  1 ->  1  hit
read offset  2 ->  2  hit
read offset  8 ->  8  miss
...
hits: 5, misses: 5
```

## Notes

The memory buffer size must be a multiple of the block size.
