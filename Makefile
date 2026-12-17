CC     = gcc
CFLAGS = -Wall -Wextra -g
B      = build

VG = valgrind --quiet --leak-check=full --error-exitcode=99 \
     --trace-children=yes --trace-children-skip=/bin/*,/usr/bin/*

PROGRAMS = $(addprefix $(B)/,file_sync gladiator tournament backup file_processor \
           scheduling guessing_game run_pstring company_manager cache_sim test_cache)

all: $(PROGRAMS)

$(B):
	mkdir -p $(B)

$(B)/file_sync $(B)/gladiator $(B)/tournament: $(B)/%: linux/processes/%.c | $(B)
	$(CC) $(CFLAGS) $< -o $@

$(B)/backup $(B)/file_processor: $(B)/%: linux/filesystem/%.c | $(B)
	$(CC) $(CFLAGS) $< -o $@

# main.c includes the other two .c files, so only main.c is compiled.
$(B)/scheduling: linux/scheduling/main.c linux/scheduling/cpu_scheduler.c linux/scheduling/focus_mode.c | $(B)
	$(CC) $(CFLAGS) $< -o $@

# The assembly uses absolute addresses, hence -no-pie.
$(B)/guessing_game: assembly/guessing_game.s | $(B)
	$(CC) -g -no-pie -z noexecstack $< -o $@

$(B)/run_pstring: assembly/run_pstring.c assembly/func_select.s assembly/pstring.s | $(B)
	$(CC) $(CFLAGS) -no-pie -z noexecstack $^ -o $@

$(B)/company_manager: c/company-manager/company_manager.c c/company-manager/company_manager.h | $(B)
	$(CC) $(CFLAGS) $< -o $@

$(B)/cache_sim: c/cache-simulator/main.c c/cache-simulator/cache.c c/cache-simulator/cache.h | $(B)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@

$(B)/test_cache: c/cache-simulator/test_cache.c c/cache-simulator/cache.c c/cache-simulator/cache.h | $(B)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@

test: $(B)/test_cache
	./$(B)/test_cache

run: all
	sh scripts/run_samples.sh

valgrind: all
	RUNNER="$(VG)" sh scripts/run_samples.sh

clean:
	rm -rf $(B)

.PHONY: all test run valgrind clean
