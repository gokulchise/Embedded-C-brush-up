/* Exercise 672: Overwrite-oldest queue with loss count */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{CAP=4};typedef struct{int a[CAP];size_t h,n;uint32_t lost;}Log;
static void push(Log*q,int v){if(q->n==CAP){q->a[q->h]=v;q->h=(q->h+1)%CAP;if(q->lost<UINT32_MAX)++q->lost;}else{q->a[(q->h+q->n)%CAP]=v;++q->n;}}
int main(void){Log q={0};for(int i=1;i<=1000;++i){push(&q,i);size_t n=i<CAP?(size_t)i:CAP;assert(q.n==n);for(size_t k=0;k<n;++k)assert(q.a[(q.h+k)%CAP]==i-(int)n+1+(int)k);assert(q.lost==(uint32_t)(i>CAP?i-CAP:0));}q.lost=UINT32_MAX;push(&q,1001);assert(q.lost==UINT32_MAX);puts("1000 inserts; latest samples and saturated loss: PASS");}
