#ifndef SUPPORT_H
#define SUPPORT_H
#define _POSIX_C_SOURCE 200809L
#include "inventory.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <inttypes.h>
#include <limits.h>
static inline uint32_t rng_next(uint32_t *s) { uint32_t x=*s; x^=x<<13; x^=x>>17; x^=x<<5; return *s=x; }
static inline double now_seconds(void) { struct timespec t; if(clock_gettime(CLOCK_MONOTONIC,&t)) {perror("clock_gettime");exit(1);}return (double)t.tv_sec+(double)t.tv_nsec/1e9; }
static inline int parse_size(const char *text, size_t *out)
{
 if (text[0] == '\0' || strspn(text, "0123456789") != strlen(text))
  return 0;
 errno = 0;
 unsigned long long value = strtoull(text, NULL, 10);
 if (errno || value > SIZE_MAX)
  return 0;
 *out = (size_t)value;
 return 1;
}
static inline int inputs(size_t n,int shuffled,Record **out,size_t **order) {
 *out=NULL;*order=NULL;
 if(n>SIZE_MAX/sizeof(Record)||n>SIZE_MAX/sizeof(size_t)||n>UINT64_MAX/UINT64_C(100000000))return 0;
 if(!n)return 1;
 Record *r=malloc(n*sizeof(*r));size_t *p=malloc(n*sizeof(*p));if(!r||!p){free(r);free(p);return 0;}
 uint32_t state=42;
 for(size_t i=0;i<n;i++){r[i].quantity=rng_next(&state)%101;r[i].unit_cents=1+rng_next(&state)%1000000;memset(r[i].description,0,96);(void)snprintf(r[i].description,96,"CSM material %zu",i);p[i]=i;}
 if(shuffled)for(size_t i=n;i>1;i--){size_t j=(size_t)rng_next(&state)%i;size_t tmp=p[i-1];p[i-1]=p[j];p[j]=tmp;}
 *out=r;*order=p;return 1;
}
/* Balanced recursive reference: O(log n) stack, excluded from all timings. */
static inline uint64_t reference_total(const Record *r,size_t n) {
 if(!n)return 0;
 if(n==1)return (uint64_t)r[0].quantity*r[0].unit_cents;
 size_t k=n/2;return reference_total(r,k)+reference_total(r+k,n-k);
}
#endif
