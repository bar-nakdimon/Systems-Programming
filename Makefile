CC     = gcc
CFLAGS = -Wall -Wextra -g
B      = build

VG = valgrind --quiet --leak-check=full --error-exitcode=99 \
     --trace-children=yes --trace-children-skip=/bin/*,/usr/bin/*

PROGRAMS = $(addprefix $(B)/,file_sync gladiator tournament backup file_processor \
           ex3 guess_game run_pstring company cache_sim test_cache)

all: $(PROGRAMS)

$(B):
	mkdir -p $(B)

$(B)/file_sync $(B)/gladiator $(B)/tournament: $(B)/%: 01-processes/%.c | $(B)
	$(CC) $(CFLAGS) $< -o $@

$(B)/backup $(B)/file_processor: $(B)/%: 02-filesystem/%.c | $(B)
	$(CC) $(CFLAGS) $< -o $@

# ex3.c includes the two .c files, so only ex3.c is compiled.
$(B)/ex3: 04-cpu-scheduler/ex3.c 04-cpu-scheduler/CPU-Scheduler.c 03-signals/Focus-Mode.c | $(B)
	$(CC) $(CFLAGS) -I03-signals $< -o $@

# The assembly uses absolute addresses, hence -no-pie.
$(B)/guess_game: 05-assembly-x86-64/main.s | $(B)
	$(CC) -g -no-pie -z noexecstack $< -o $@

$(B)/run_pstring: 05-assembly-x86-64/run_pstring.c 05-assembly-x86-64/func_select.s 05-assembly-x86-64/pstring.s | $(B)
	$(CC) $(CFLAGS) -no-pie -z noexecstack $^ -o $@

$(B)/company: 06-c-memory/ex_5.c 06-c-memory/ex_5.h | $(B)
	$(CC) $(CFLAGS) $< -o $@

$(B)/cache_sim: 07-cache-simulator/main.c 07-cache-simulator/cache.c 07-cache-simulator/cache.h | $(B)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@

$(B)/test_cache: 07-cache-simulator/test_cache.c 07-cache-simulator/cache.c 07-cache-simulator/cache.h | $(B)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@

test: $(B)/test_cache
	./$(B)/test_cache

run: all
	sh run_samples.sh

valgrind: all
	RUNNER="$(VG)" sh run_samples.sh

clean:
	rm -rf $(B)

.PHONY: all test run valgrind clean
