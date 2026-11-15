# CSM Construction inventory optimization MVP

Jesse Leyva — Computer Systems Final Project Part 2

This C project totals material quantity × unit price in integer cents. The baseline uses individually allocated linked nodes containing 96-byte descriptions. The optimized version retains every description but separates it from a contiguous array of 8-byte numeric records. Both perform the same O(n) arithmetic and preserve logical traversal order.

## Build and run

Requires GCC or Clang with C11 and POSIX clock_gettime, Make, and Python 3 (standard library only). On macOS, `gcc` may invoke Apple Clang; record the actual compiler when comparing results.

```sh
make
./test_inventory
./baseline 1048576 shuffled
./optimized 1048576 shuffled
python3 run_benchmarks.py
```

Direct standalone builds also work:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 baseline.c -o baseline
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 optimized.c -o optimized
```

Standalone output contains `N`, `total_cents`, and build/scan/cleanup seconds. Compare totals; timing fields will differ. Zero input is supported. Test data are synthetic, deterministic, seed 42; quantities are 0–100 and prices 1–1,000,000 cents. This is a systems experiment, not actual company inventory.

## Results and method

See [the five-section analysis document](docs/Final_Project_MVP_Jesse_Leyva.docx), [summary](results/summary.csv), [raw measurements](results/raw_batches.csv), and [environment](results/environment.json).

The primary build uses `-O2 -fno-lto`, separate translation units, and a volatile result sink. Each size/layout receives 3 warmup scans and 20 batches; each pair shares the same calibrated repetition count, with alternating execution order. Scan times exclude input generation, allocations, printing, and cleanup. Reported speedup is baseline median / optimized median, with IQR in the summary. Builds and frees are separate single samples, not repeated medians.

Five sizes (1,024–1,048,576) run in ordered and seeded shuffled layout. At 1,048,576 shuffled records, scan medians are 185.711 ms vs 0.335142 ms, or 554.13× on this particular host. Ordered traversal at that size is 37.53×. These large gains describe repeated scans of a deliberately unfavorable linked representation; they do not predict application-wide gains.

**Proposal deviations:** measurements were made in a shared Linux/x86-64 AMD EPYC 9V74 environment, not the proposed Mac/ARM64 system. The faster-batch calibration target is 5 ms rather than 100 ms to keep the much slower linked measurements practical. Rerun on the target Mac with `python3 run_benchmarks.py --batches 20 --target-ms 100` for the proposed final protocol. Cache sizes, frequency, CPU affinity, and hardware cache-miss counters were not controlled or exposed. These results suggest locality and dependent-load effects; they do not directly measure cache misses.

## Correctness and memory ownership

`test_inventory.c` verifies empty input, maximum uint32 product, zero quantities, random ordered/shuffled data, identical numeric fields and descriptions in logical order, size overflow, every injected node-allocation failure position, both optimized allocation failures, and repeated cleanup. A balanced recursive reference total supplies independent validation outside timings; scan and cleanup remain iterative. Production inputs are bounded to avoid uint64 total overflow. Public constructors require a valid input permutation and a representable aggregate total.

Baseline ownership: N nodes plus a temporary N-pointer construction array freed before scans. Optimized ownership: one hot array and one descriptions array. Both constructors unwind partial allocations; free routines reset pointers. Input records/order are caller-owned and freed separately. Memory at 1M records: baseline nodes 112 MiB; optimized hot 8 MiB + cold 96 MiB = 104 MiB, excluding allocator overhead and temporary inputs. Numeric scanning touches only the hot 8 MiB in the optimized layout.

Run instrumented checks:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -O1 -g \
  -fsanitize=address,undefined -fno-omit-frame-pointer \
  -DTRACK_ALLOCATIONS -DINVENTORY_LIBRARY \
  baseline.c optimized.c test_inventory.c allocation_tracker.c -o test_sanitized
ASAN_OPTIONS=detect_leaks=0 ./test_sanitized
```

AddressSanitizer/UBSan pass, and the test-only allocation wrapper reports zero outstanding allocations after success/failure tests. LeakSanitizer itself cannot operate under this environment's ptrace restrictions; `results/sanitizers.txt` preserves that failure. Do not interpret the wrapper as a complete substitute for an external leak detector. On an unrestricted target, rerun with `ASAN_OPTIONS=detect_leaks=1` or Valgrind.

## Assembly

Real Compiler Explorer screenshots in `images/` show both critical functions with x86-64 GCC 14.2, `-O2 -std=c11`. Local full-function output is in `assembly/`; regenerate with `make assembly` (Intel syntax is for x86). Both loops are scalar here. Baseline loads its next pointer at offset 104; optimized advances its address by 8. Multiply and accumulation remain equivalent. Improvement originates in the data representation and address dependency, not a lower algorithmic complexity or a claimed SIMD transformation.

## Files and next steps

- `baseline.c`, `optimized.c`, `inventory.h`: implementations and types.
- `support.h`, `standalone.h`: reproducible inputs, recursive reference and CLI.
- `benchmark.c`, `run_benchmarks.py`: paired measurement and statistics.
- `test_inventory.c`, `allocation_tracker.*`: correctness/failure tests and allocation balance.
- `results/`, `images/`, `assembly/`, `docs/`: measured evidence and report.

Next: measure on the target Mac, restore the 100 ms target, compare O0/O2/O3, run an unrestricted leak detector, and evaluate end-to-end construction plus repeated scans. Preserve correctness while considering alignment or compiler vectorization as separate experiments. This MVP applies the proposal's primary hot/cold memory-layout optimization.
