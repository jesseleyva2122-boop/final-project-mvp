#define _POSIX_C_SOURCE 200809L
/* Hot/cold split: numeric items stream contiguously; descriptions are retained. */
#include "inventory.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "allocation_tracker.h"
int optimized_build(Optimized *o,const Record *r,const size_t *order,size_t n,size_t fail_after) {
 o->hot=NULL;o->descriptions=NULL;o->n=0;
 if(n>SIZE_MAX/sizeof(HotItem)||n>SIZE_MAX/96)return 0;
 if(!n)return 1;
 o->hot=(fail_after==0)?NULL:malloc(n*sizeof(*o->hot));if(!o->hot)return 0;
 o->descriptions=(fail_after==1)?NULL:malloc(n*sizeof(*o->descriptions));
 if(!o->descriptions){free(o->hot);o->hot=NULL;return 0;}
 for(size_t i=0;i<n;i++){size_t j=order[i];o->hot[i].quantity=r[j].quantity;o->hot[i].unit_cents=r[j].unit_cents;memcpy(o->descriptions[i],r[j].description,96);}
 o->n=n;return 1;
}
uint64_t optimized_total(const HotItem *items,size_t n) {
 uint64_t total=0;
 for(size_t i=0;i<n;i++)total+=(uint64_t)items[i].quantity*items[i].unit_cents;
 return total;
}
void optimized_free(Optimized *o){free(o->hot);free(o->descriptions);o->hot=NULL;o->descriptions=NULL;o->n=0;}
#ifndef INVENTORY_LIBRARY
#define BASELINE_PROGRAM 0
#include "standalone.h"
#endif
