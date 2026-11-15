#define TRACKER_IMPLEMENTATION
#include "allocation_tracker.h"
#include <assert.h>
size_t tracker_live=0;
void *tracked_malloc(size_t bytes){void *p=malloc(bytes);if(p)tracker_live++;return p;}
void tracked_free(void *p){if(p){assert(tracker_live>0);tracker_live--;}free(p);}
