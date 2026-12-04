CC = gcc
OPT ?= -O2
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror $(OPT) -fno-lto
all: baseline optimized benchmark test_inventory
baseline: baseline.c inventory.h standalone.h support.h allocation_tracker.h
	$(CC) $(CFLAGS) baseline.c -o $@
optimized: optimized.c inventory.h standalone.h support.h allocation_tracker.h
	$(CC) $(CFLAGS) optimized.c -o $@
baseline.o: baseline.c inventory.h allocation_tracker.h
	$(CC) $(CFLAGS) -DINVENTORY_LIBRARY -c baseline.c -o $@
optimized.o: optimized.c inventory.h allocation_tracker.h
	$(CC) $(CFLAGS) -DINVENTORY_LIBRARY -c optimized.c -o $@
benchmark: benchmark.c baseline.o optimized.o support.h
	$(CC) $(CFLAGS) benchmark.c baseline.o optimized.o -o $@
test_inventory: test_inventory.c baseline.o optimized.o support.h
	$(CC) $(CFLAGS) test_inventory.c baseline.o optimized.o -o $@
assembly:
	$(CC) $(CFLAGS) -DINVENTORY_LIBRARY -S -masm=intel baseline.c -o assembly/baseline_O2.s
	$(CC) $(CFLAGS) -DINVENTORY_LIBRARY -S -masm=intel optimized.c -o assembly/optimized_O2.s
clean:
	rm -f baseline optimized benchmark test_inventory *.o test_sanitized
.PHONY: all clean assembly
