// Small tests for the cache simulator (added after submission).
#include <assert.h>
#include <stdio.h>
#include "cache.h"

static uchar memory[64];

static void test_cold_miss_then_hit_in_same_block(void) {
    cache_t c = initialize_cache(1, 3, 2, 2);
    assert(read_byte(&c, memory, 5) == 5);
    assert(read_byte(&c, memory, 6) == 6);
    assert(c.misses == 1 && c.hits == 1);
    free_cache(&c);
}

static void test_lfu_keeps_the_frequently_used_line(void) {
    cache_t c = initialize_cache(0, 4, 2, 2);  // one set, two lines
    read_byte(&c, memory, 0);                  // miss: A
    read_byte(&c, memory, 0);                  // hit:  A (frequency 2)
    read_byte(&c, memory, 4);                  // miss: B
    read_byte(&c, memory, 8);                  // miss: C evicts B
    read_byte(&c, memory, 0);                  // hit:  A is still cached
    assert(c.hits == 2 && c.misses == 3);
    read_byte(&c, memory, 4);                  // miss: B was evicted
    assert(c.misses == 4);
    free_cache(&c);
}

static void test_sets_are_independent(void) {
    cache_t c = initialize_cache(1, 3, 2, 1);
    read_byte(&c, memory, 0);                  // set 0
    read_byte(&c, memory, 4);                  // set 1
    read_byte(&c, memory, 0);
    read_byte(&c, memory, 4);
    assert(c.hits == 2 && c.misses == 2);
    free_cache(&c);
}

int main(void) {
    for (int i = 0; i < 64; ++i)
        memory[i] = (uchar)i;
    test_cold_miss_then_hit_in_same_block();
    test_lfu_keeps_the_frequently_used_line();
    test_sets_are_independent();
    printf("all cache tests passed\n");
    return 0;
}
