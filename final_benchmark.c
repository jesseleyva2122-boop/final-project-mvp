#define _POSIX_C_SOURCE 200809L
#include "support.h"

uint64_t optimized_total_O0(const HotItem *, size_t);
uint64_t optimized_total_O3(const HotItem *, size_t);

static volatile uint64_t sink;

static double measure_scan(unsigned variant, const Baseline *base,
                           const Optimized *opt, size_t repetitions)
{
    double start = now_seconds();
    for (size_t i = 0; i < repetitions; ++i) {
        switch (variant) {
        case 0: sink = baseline_total(base->head); break;
        case 1: sink = optimized_total_O0(opt->hot, opt->n); break;
        case 2: sink = optimized_total(opt->hot, opt->n); break;
        case 3: sink = optimized_total_O3(opt->hot, opt->n); break;
        }
    }
    return now_seconds() - start;
}

static int lifecycle(int use_baseline, const Record *records, const size_t *order,
                     size_t n, uint64_t expected, double *elapsed)
{
    double start = now_seconds();
    if (use_baseline) {
        Baseline inventory;
        if (!baseline_build(&inventory, records, order, n, SIZE_MAX))
            return 0;
        sink = baseline_total(inventory.head);
        baseline_free(&inventory);
    } else {
        Optimized inventory;
        if (!optimized_build(&inventory, records, order, n, SIZE_MAX))
            return 0;
        sink = optimized_total(inventory.hot, inventory.n);
        optimized_free(&inventory);
    }
    *elapsed = now_seconds() - start;
    return sink == expected;
}

int main(int argc, char **argv)
{
    const char *variants[] = {"baseline_O2", "optimized_O0", "optimized_O2", "optimized_O3"};
    size_t n, trials, target_ms;
    if (argc != 5 || !parse_size(argv[1], &n) || n == 0 ||
        (strcmp(argv[2], "ordered") != 0 && strcmp(argv[2], "shuffled") != 0) ||
        !parse_size(argv[3], &trials) || trials < 4 ||
        !parse_size(argv[4], &target_ms) || target_ms == 0) {
        fprintf(stderr, "Usage: %s N ordered|shuffled trials target_ms (trials >= 4)\n", argv[0]);
        return 1;
    }

    Record *records;
    size_t *order;
    if (!inputs(n, strcmp(argv[2], "shuffled") == 0, &records, &order))
        return 2;

    const uint64_t expected = reference_total(records, n);
    Baseline base = {0};
    Optimized opt = {0};
    int status = 2;
    if (!baseline_build(&base, records, order, n, SIZE_MAX) ||
        !optimized_build(&opt, records, order, n, SIZE_MAX))
        goto cleanup_scans;

    size_t reps[] = {1, 1, 1, 1};
    printf("workload,n,layout,variant,trial,repetitions,batch_seconds,total_cents\n");
    for (unsigned v = 0; v < 4; ++v) {
        measure_scan(v, &base, &opt, 3);
        if (sink != expected)
            goto cleanup_scans;
        while (measure_scan(v, &base, &opt, reps[v]) < (double)target_ms / 1000) {
            if (reps[v] > SIZE_MAX / 2)
                goto cleanup_scans;
            reps[v] *= 2;
        }
    }
    /* Rotate each variant through all four positions over each group of trials. */
    for (size_t t = 0; t < trials; ++t) {
        for (unsigned slot = 0; slot < 4; ++slot) {
            unsigned v = (slot + t % 4) % 4;
            double seconds = measure_scan(v, &base, &opt, reps[v]);
            printf("scan,%zu,%s,%s,%zu,%zu,%.12f,%" PRIu64 "\n",
                   n, argv[2], variants[v], t + 1, reps[v], seconds, expected);
        }
    }
    status = 0;

cleanup_scans:
    baseline_free(&base);
    optimized_free(&opt);
    if (status == 0) {
        /* Reuse the same inputs and alternate allocator order across trials. */
        for (size_t t = 0; t < trials && status == 0; ++t) {
            for (unsigned slot = 0; slot < 2; ++slot) {
                unsigned v = ((slot + t % 2) % 2) * 2;
                double seconds;
                if (!lifecycle(v == 0, records, order, n, expected, &seconds)) {
                    status = 2;
                    break;
                }
                printf("lifecycle,%zu,%s,%s,%zu,1,%.12f,%" PRIu64 "\n",
                       n, argv[2], variants[v], t + 1, seconds, expected);
            }
        }
    }
    free(records);
    free(order);
    return status;
}
