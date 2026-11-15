#ifndef ALLOCATION_TRACKER_H
#define ALLOCATION_TRACKER_H
#include <stdlib.h>
#ifdef TRACK_ALLOCATIONS
extern size_t tracker_live;
void *tracked_malloc(size_t bytes);
void tracked_free(void *pointer);
#ifndef TRACKER_IMPLEMENTATION
#define malloc tracked_malloc
#define free tracked_free
#endif
#endif
#endif
