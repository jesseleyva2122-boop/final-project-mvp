#define _POSIX_C_SOURCE 200809L
#include "inventory.h"

#include <stdlib.h>
#include <string.h>

#include "allocation_tracker.h"

int optimized_build(Optimized *out, const Record *records, const size_t *order,
                    size_t n, size_t fail_after)
{
    if (out == NULL)
        return 0;

    *out = (Optimized){0};
    if (n > SIZE_MAX / sizeof(*out->hot) ||
        n > SIZE_MAX / sizeof(*out->descriptions))
        return 0;
    if (n == 0)
        return 1;
    if (records == NULL || order == NULL || fail_after == 0)
        return 0;

    out->hot = malloc(n * sizeof(*out->hot));
    if (out->hot == NULL)
        return 0;

    if (fail_after != 1)
        out->descriptions = malloc(n * sizeof(*out->descriptions));
    if (out->descriptions == NULL) {
        optimized_free(out);
        return 0;
    }

    uint64_t total = 0;
    for (size_t i = 0; i < n; ++i) {
        if (order[i] >= n) {
            optimized_free(out);
            return 0;
        }
        const Record *source = &records[order[i]];
        uint64_t cost = (uint64_t)source->quantity * source->unit_cents;
        if (cost > UINT64_MAX - total) {
            optimized_free(out);
            return 0;
        }
        total += cost;

        /* Preserve logical order while keeping descriptions out of the scan. */
        out->hot[i] = (HotItem){source->quantity, source->unit_cents};
        memcpy(out->descriptions[i], source->description,
               sizeof(*out->descriptions));
    }
    out->n = n;
    return 1;
}

uint64_t optimized_total(const HotItem *items, size_t n)
{
    /* Eight bytes per item. The next address is independent of loaded values. */
    uint64_t total = 0;
    for (size_t i = 0; i < n; ++i)
        total += (uint64_t)items[i].quantity * items[i].unit_cents;
    return total;
}

void optimized_free(Optimized *inventory)
{
    free(inventory->hot);
    free(inventory->descriptions);
    *inventory = (Optimized){0};
}

#ifndef INVENTORY_LIBRARY
#define BASELINE_PROGRAM 0
#include "standalone.h"
#endif
