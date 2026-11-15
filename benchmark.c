#define _POSIX_C_SOURCE 200809L
#include "support.h"
static volatile uint64_t sink;
static double measure_b(const Baseline *b,size_t k){double t=now_seconds();for(size_t i=0;i<k;i++)sink=baseline_total(b->head);return now_seconds()-t;}
static double measure_o(const Optimized *o,size_t k){double t=now_seconds();for(size_t i=0;i<k;i++)sink=optimized_total(o->hot,o->n);return now_seconds()-t;}
int main(int argc,char **argv) {
 if(argc<5){fprintf(stderr,"Usage: benchmark N ordered|shuffled batches target_ms\n");return 1;}
 size_t n,batches,target_ms;if(!parse_size(argv[1],&n)||!n||!parse_size(argv[3],&batches)||!batches||!parse_size(argv[4],&target_ms)||!target_ms)return 1;
 int shuffled=strcmp(argv[2],"shuffled")==0;Record *r;size_t *order;
 if(!inputs(n,shuffled,&r,&order))return 1;
 uint64_t expected=reference_total(r,n);Baseline b;Optimized o;
 double t=now_seconds();if(!baseline_build(&b,r,order,n,SIZE_MAX)){free(r);free(order);return 1;}double bb=now_seconds()-t;
 t=now_seconds();if(!optimized_build(&o,r,order,n,SIZE_MAX)){baseline_free(&b);free(r);free(order);return 1;}double ob=now_seconds()-t;
 /* Inputs no longer needed; pointer-array construction scratch was freed. */
 free(r);free(order);
 if(baseline_total(b.head)!=expected||optimized_total(o.hot,o.n)!=expected){baseline_free(&b);optimized_free(&o);return 2;}
 for(int j=0;j<3;j++){sink=baseline_total(b.head);sink=optimized_total(o.hot,o.n);}
 size_t k=1;double target=(double)target_ms/1000;
 for(;;){double a=measure_b(&b,k),v=measure_o(&o,k);if((a<v?a:v)>=target)break;if(k>SIZE_MAX/2){baseline_free(&b);optimized_free(&o);return 3;}k*=2;}
 printf("kind,n,layout,batch,k,baseline_s,optimized_s,total_cents\n");
 for(size_t j=0;j<batches;j++){
  double a,v;if(j%2){v=measure_o(&o,k);a=measure_b(&b,k);}else{a=measure_b(&b,k);v=measure_o(&o,k);}
  printf("scan,%zu,%s,%zu,%zu,%.12f,%.12f,%" PRIu64 "\n",n,argv[2],j,k,a,v,expected);fflush(stdout);
 }
 t=now_seconds();baseline_free(&b);double bf=now_seconds()-t;t=now_seconds();optimized_free(&o);double of=now_seconds()-t;
 fprintf(stderr,"setup_cleanup,%zu,%s,%.9f,%.9f,%.9f,%.9f,node=%zu,hot=%zu\n",n,argv[2],bb,ob,bf,of,sizeof(Node),sizeof(HotItem));
 return sink!=expected;
}
