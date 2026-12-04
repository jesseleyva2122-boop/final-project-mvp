#ifndef INVENTORY_H
#define INVENTORY_H
#include <stdint.h>
#include <stddef.h>
typedef struct { uint32_t quantity, unit_cents; char description[96]; } Record;
typedef struct Node { uint32_t quantity, unit_cents; char description[96]; struct Node *next; } Node;
typedef struct { uint32_t quantity, unit_cents; } HotItem;
typedef struct { Node *head; size_t n; } Baseline;
typedef struct { HotItem *hot; char (*descriptions)[96]; size_t n; } Optimized;
/* Build into an empty or uninitialized destination. Free it before rebuilding.
 * Nonempty inputs require n records and a valid permutation of 0 through n-1.
 * Baseline inputs must also have a representable sum. Optimized build rejects
 * out-of-range indices and aggregate overflow before publishing a result. */
int baseline_build(Baseline *, const Record *, const size_t *, size_t, size_t);
void baseline_free(Baseline *);
uint64_t baseline_total(const Node *);
int optimized_build(Optimized *, const Record *, const size_t *, size_t, size_t);
void optimized_free(Optimized *);
uint64_t optimized_total(const HotItem *, size_t);
#endif
