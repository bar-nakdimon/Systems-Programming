# Cache simulator

A set-associative cache: an offset is split into tag, set index and block offset with bit operations; `read_byte` returns the byte and loads the block on a miss.

Replacement policy: **LFU**. Every access increments the line's frequency and the line with the lowest frequency is evicted.

Added after the original submission: real LFU counting (the counter was previously never incremented on a hit), hit/miss counters, `free_cache`, `main.c` and `test_cache.c`. `cache.h` was originally reconstructed from the `.c` file.

The memory buffer passed to `read_byte` must have a size that is a multiple of the block size.

## Sample output (excerpt)

```
read offset  0 ->  0  miss
read offset  1 ->  1  hit
read offset  2 ->  2  hit
read offset  8 ->  8  miss
...
hits: 5, misses: 5
```
