#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Wrap-safe event-rate window */
typedef struct{uint32_t a[8];size_t h,n;} Log;
static void add(Log *q,uint32_t t){if(q->n==8){q->a[q->h]=t;q->h=(q->h+1)%8;}else{q->a[(q->h+q->n)%8]=t;++q->n;}}
static size_t rate(const Log *q,uint32_t now,uint32_t maxage){size_t c=0;for(size_t i=0;i<q->n;i++)if((uint32_t)(now-q->a[(q->h+i)%8])<=maxage)++c;return c;}

int main(void)
{
Log q={0};uint32_t start=UINT32_MAX-4U;for(uint32_t i=0;i<32;i++){add(&q,start+i);for(uint32_t age=0;age<12;age++){size_t expected=(size_t)age+1;if(expected>(size_t)i+1)expected=(size_t)i+1;if(expected>8)expected=8;assert(rate(&q,start+i,age)==expected);}}puts("384 rollover window queries: PASS");
return 0;
}
