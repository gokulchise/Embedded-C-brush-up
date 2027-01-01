#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Timestamped circular sensor history */
typedef struct{uint32_t tick;int v;} Sample;
typedef struct{Sample a[4];size_t h,n;} History;
static void push(History *h,Sample s){if(h->n==4){h->a[h->h]=s;h->h=(h->h+1)%4;}else{h->a[(h->h+h->n)%4]=s;++h->n;}}
static size_t recent(const History *h,uint32_t now,uint32_t age){size_t n=0;for(size_t i=0;i<h->n;i++)if((uint32_t)(now-h->a[(h->h+i)%4].tick)<=age)++n;return n;}

int main(void)
{
History h={0};for(uint32_t i=0;i<6;i++)push(&h,(Sample){UINT32_MAX-2U+i,(int)i});assert(h.n==4);for(uint32_t a=0;a<8;a++)assert(recent(&h,2,a)==(a<3?(size_t)a+1:4));puts("8 age queries across tick wrap: PASS");
return 0;
}
