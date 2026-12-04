# CSM Construction inventory scan optimization

Jesse Leyva · Computer Systems Final Project Part 3

This project computes total material value in integer cents. The baseline allocates a linked node per record. The optimized version packs quantity and unit price into contiguous 8-byte records and stores each 96-byte description in a parallel array. Both preserve logical record order, retain the descriptions, and compute the same O(n) sum.

## Build and verify

Use GCC or Clang with C11 and POSIX `clock_gettime`, Make, and Python 3. The benchmark runner uses the Python standard library.

```sh
make
./test_inventory
./baseline 17 shuffled
./optimized 17 shuffled
./optimized 0 ordered
```

The first two inventory commands both return `N=17 total_cents=339098097`. The empty inventory returns `N=0 total_cents=0`. The CLI also prints build, scan, and cleanup time in seconds. The default is 65,536 ordered synthetic records. The generator uses seed 42, quantities 0–100 and prices 1–1,000,000 cents. No company data is required.

Build standalone variants directly from the repository root.

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -O2 baseline.c -o baseline
for level in 0 2 3; do
  gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -O"$level" optimized.c -o "optimized_O$level"
done
./optimized_O3 17 shuffled
```

The built-in CLI demos report a single scan. Use the benchmark harness for measurements.

## Reproduce the final results

```sh
python3 run_final_benchmarks.py --trials 20 --target-ms 5 --output results/reproduction
# Optional on Linux: prefix with taskset -c CPU using an allowed CPU number.
```

The harness uses paired source inputs and externally linked kernels. It measures four variants in rotating order and calibrates each variant independently to at least 5 ms per scan batch. Times are normalized by repetitions. At `-O2`, a separate timed workload builds the representation, scans once and frees it. Source generation and reference checking are outside the timers. The suite runs all five sizes in ordered and seeded shuffled input and reports 20-trial medians and IQRs. The [raw measurements](results/final/raw_trials.csv), [summary](results/final/summary.csv), and [environment](results/final/environment.json) preserve this run.

| At 1,048,576 records | Baseline `-O2` | Optimized `-O2` | Speedup |
| --- | ---: | ---: | ---: |
| Ordered, scan | 11.820 ms | 0.308062 ms | 38.37× |
| Shuffled, scan | 180.754 ms | 0.312687 ms | 578.07× |
| Ordered, build + scan + free | 47.297 ms | 16.698 ms | 2.83× |
| Shuffled, build + scan + free | 456.309 ms | 163.690 ms | 2.79× |

The shuffled optimized scan at the largest size takes 1.871607 ms at `-O0`, 0.312687 ms at `-O2`, and 0.308112 ms at `-O3`. The additional `-O3` improvement is small relative to run variability there. These numbers describe a shared, CPU-pinned Linux x86-64 run on AMD EPYC 9V74 with GCC 14.2.0. The shuffled linked list deliberately stresses pointer chasing. Lifecycle times vary with allocator and page behavior.

## Ownership and edge cases

Build into an empty or uninitialized destination and free it before rebuilding. Callers retain ownership of source records and the index permutation. The optimized constructor checks null inputs, allocation-size overflow, out-of-range indices and overflow of the aggregate value. The API requires a valid permutation, including unique indices. Baseline callers must also ensure a representable total. The fast optimized scan assumes its input comes from a successful constructor or satisfies the same bounds. Both cleanup functions reset initialized destinations and allow repeated cleanup. The optimized representation owns two arrays. The baseline owns its nodes and releases its temporary pointer array before returning from construction.

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -O1 -g \
  -fsanitize=address,undefined -fno-omit-frame-pointer \
  -DTRACK_ALLOCATIONS -DINVENTORY_LIBRARY \
  baseline.c optimized.c test_inventory.c allocation_tracker.c -o test_sanitized
ASAN_OPTIONS=detect_leaks=0 ./test_sanitized
```

ASan/UBSan and the allocation tracker passed for normal and injected-failure cases. The [verification log](results/final/correctness.txt) also records LeakSanitizer's ptrace restriction on the benchmark host. Use `ASAN_OPTIONS=detect_leaks=1` on an unrestricted host for independent leak verification.

## Assembly and troubleshooting

- The [baseline](images/ce_baseline.jpg) and [optimized](images/ce_optimized.jpg) Compiler Explorer captures use x86-64 GCC 14.2 at `-O2`. The final scan uses the same arithmetic and layout. Locally reproduced kernel assembly for each level is under [assembly](assembly/).
- Generate a listing with `gcc -std=c11 -O2 -DINVENTORY_LIBRARY -S -masm=intel optimized.c -o /tmp/optimized.s`. Omit `-masm=intel` on ARM. Compiler Explorer accepts the kernel and its types from `inventory.h`.
- If Make reuses a previous optimization level, run `make clean` before changing `OPT`. The final benchmark runner builds fresh objects on each invocation.
- A usage error means the size must contain only decimal digits and the layout must be `ordered` or `shuffled`. If memory is limited, use a smaller standalone size. The largest paired scan keeps both representations and their inputs live during construction.
- On macOS, check `gcc --version`. Use `--cc` to select an installed compiler. Expect different measurements on ARM64. The prior MVP results remain in `results/` outside the `final/` directory.
