/* Standalone correctness/timing demo; rigorous benchmark uses separate TUs. */
#include "support.h"
int main(int argc,char **argv) {
 size_t n = 65536;
 if (argc > 3 || (argc > 1 && !parse_size(argv[1], &n)) ||
     (argc > 2 && strcmp(argv[2], "ordered") != 0 && strcmp(argv[2], "shuffled") != 0)) {
  fprintf(stderr, "Usage: %s [N [ordered|shuffled]]\n", argv[0]);
  return 1;
 }
 int shuffled=argc>2&&strcmp(argv[2],"shuffled")==0;
 Record *r;size_t *order;if(!inputs(n,shuffled,&r,&order)){fprintf(stderr,"Input allocation/range failure\n");return 1;}
 uint64_t total=0;double start=now_seconds();
#if BASELINE_PROGRAM
 Baseline b;if(!baseline_build(&b,r,order,n,SIZE_MAX)){fprintf(stderr,"Inventory construction failed\n");free(r);free(order);return 1;}
 double build=now_seconds()-start;start=now_seconds();total=baseline_total(b.head);double scan=now_seconds()-start;start=now_seconds();baseline_free(&b);
#else
 Optimized o;if(!optimized_build(&o,r,order,n,SIZE_MAX)){fprintf(stderr,"Inventory construction failed\n");free(r);free(order);return 1;}
 double build=now_seconds()-start;start=now_seconds();total=optimized_total(o.hot,o.n);double scan=now_seconds()-start;start=now_seconds();optimized_free(&o);
#endif
 double cleanup=now_seconds()-start;uint64_t expected=reference_total(r,n);free(r);free(order);
 printf("N=%zu total_cents=%" PRIu64 " build_s=%.9f scan_s=%.9f cleanup_s=%.9f\n",n,total,build,scan,cleanup);
 return total!=expected;
}
