// Set-associative cache simulator with LFU replacement.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cache.h"

cache_t initialize_cache(uchar s, uchar t, uchar b, uchar E) {
    cache_t cache;
    cache.s = s;
    cache.t = t;
    cache.b = b;
    cache.E = E;
    cache.hits = 0;
    cache.misses = 0;
    int S = 1 << s;
    cache.cache = (cache_line_t**) malloc(S * sizeof (cache_line_t*));
    for (int i = 0; i < S; ++i) {
        cache.cache[i] = (cache_line_t*) malloc(E * sizeof (cache_line_t));
        for (int j = 0; j < E; ++j) {
            cache.cache[i][j].valid = 0;
            cache.cache[i][j].frequency = 0;
            cache.cache[i][j].tag = -1;
            cache.cache[i][j].block = (uchar*)malloc((1 << b) * sizeof(uchar));
            memset(cache.cache[i][j].block, 0, (1 << b));
        }
    }
    return cache;
}
// Returns the byte at start[off], loading its block on a miss.
// Replacement is LFU: every access to a line increments its frequency and the
// least frequently used line of the set is evicted (ties: lowest index).
// Empty lines have frequency 0, so they are filled first.
uchar read_byte(cache_t *cache, uchar *start, long int off) {
    int S = 1 << cache->s;
    int B = 1 << cache->b;
    int set_index = (off >> cache->b) & (S - 1);
    long int tag = off >> (cache->s + cache->b);
    int block_offset = off & (B - 1);
    cache_line_t *set = cache->cache[set_index];
    for (int i = 0; i < cache->E; ++i) {
        if (set[i].valid && set[i].tag == tag) {
            set[i].frequency++;
            cache->hits++;
            return set[i].block[block_offset];
        }
    }
    cache->misses++;
    int victim = 0;
    for (int i = 1; i < cache->E; ++i) {
        if (set[i].frequency < set[victim].frequency)
            victim = i;
    }
    set[victim].valid = 1;
    set[victim].frequency = 1;
    set[victim].tag = tag;
    memcpy(set[victim].block, &start[off - block_offset], B);
    return set[victim].block[block_offset];
}

// Releases every block, set and the set table.
void free_cache(cache_t *cache) {
    for (int i = 0; i < (1 << cache->s); ++i) {
        for (int j = 0; j < cache->E; ++j)
            free(cache->cache[i][j].block);
        free(cache->cache[i]);
    }
    free(cache->cache);
    cache->cache = NULL;
}
