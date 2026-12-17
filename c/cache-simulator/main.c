// Runs a sample access sequence and prints hits and misses (added after submission).
#include <stdio.h>
#include "cache.h"

int main(void) {
    uchar memory[64];
    for (int i = 0; i < 64; ++i)
        memory[i] = (uchar)i;

    // 2 sets (s=1), 4-byte blocks (b=2), 2 lines per set, 3 tag bits.
    cache_t cache = initialize_cache(1, 3, 2, 2);
    long int offsets[] = {0, 1, 2, 8, 0, 16, 3, 8, 4, 5};
    int n = sizeof(offsets) / sizeof(offsets[0]);

    for (int i = 0; i < n; ++i) {
        long int before = cache.hits;
        uchar value = read_byte(&cache, memory, offsets[i]);
        printf("read offset %2ld -> %2d  %s\n", offsets[i], value,
               cache.hits > before ? "hit" : "miss");
    }
    printf("hits: %ld, misses: %ld\n", cache.hits, cache.misses);
    free_cache(&cache);
    return 0;
}
