#define _POSIX_C_SOURCE 200809L
#include "allocation_tracker.h"
#include "support.h"
#include <assert.h>
static void check(Record *r,size_t *order,size_t n){
 Baseline b;Optimized o;assert(baseline_build(&b,r,order,n,SIZE_MAX));assert(optimized_build(&o,r,order,n,SIZE_MAX));
 uint64_t expected=reference_total(r,n);assert(baseline_total(b.head)==expected);assert(optimized_total(o.hot,n)==expected);
 Node *p=b.head;for(size_t i=0;i<n;i++,p=p->next){assert(p);assert(p->quantity==o.hot[i].quantity&&p->unit_cents==o.hot[i].unit_cents);assert(!memcmp(p->description,o.descriptions[i],96));assert(!memcmp(p->description,r[order[i]].description,96));}assert(!p);
 baseline_free(&b);optimized_free(&o);baseline_free(&b);optimized_free(&o);
}
int main(void){
 check(NULL,NULL,0);Record one={0};size_t index=0;one.quantity=UINT32_MAX;one.unit_cents=UINT32_MAX;check(&one,&index,1);one.quantity=0;check(&one,&index,1);
 const size_t sizes[]={1,17,1024,8192};for(size_t a=0;a<4;a++)for(int shuffled=0;shuffled<2;shuffled++){Record *r;size_t *order;assert(inputs(sizes[a],shuffled,&r,&order));check(r,order,sizes[a]);free(r);free(order);}
 Record *r;size_t *order;assert(inputs(17,1,&r,&order));
 for(size_t fail=0;fail<17;fail++){Baseline b;assert(!baseline_build(&b,r,order,17,fail));assert(!b.head);baseline_free(&b);}
 for(size_t fail=0;fail<2;fail++){Optimized o;assert(!optimized_build(&o,r,order,17,fail));assert(!o.hot&&!o.descriptions);optimized_free(&o);}
 Baseline b;Optimized o;assert(!baseline_build(&b,NULL,NULL,SIZE_MAX,SIZE_MAX));assert(!optimized_build(&o,NULL,NULL,SIZE_MAX,SIZE_MAX));
 Record overflow[2] = {one, one};
 overflow[0].quantity = UINT32_MAX;
 overflow[1].quantity = UINT32_MAX;
 const size_t two[] = {0, 1};
 const size_t invalid[] = {0, 2};
 assert(!optimized_build(&o, overflow, two, 2, SIZE_MAX));
 assert(!o.hot && !o.descriptions && o.n == 0);
 assert(!optimized_build(&o, overflow, invalid, 2, SIZE_MAX));
 assert(!o.hot && !o.descriptions && o.n == 0);
 assert(!optimized_build(&o, NULL, two, 2, SIZE_MAX));
 assert(!optimized_build(&o, overflow, NULL, 2, SIZE_MAX));
 assert(!optimized_build(NULL, overflow, two, 2, SIZE_MAX));
 free(r);free(order);
#ifdef TRACK_ALLOCATIONS
 assert(tracker_live==0);puts("PASS allocation balance zero after all success and injected failure cases");
#endif
 puts("PASS empty, maximum product, zero quantity, random ordered/shuffled, descriptions/order, partial allocations, size and sum overflow, invalid indices and null inputs, repeated cleanup");return 0;
}
