#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Budgeted ring-buffer draining */
typedef struct { uint8_t a[8];size_t head,n; } Ring;
static size_t drain(Ring *q,uint8_t *out,size_t budget){
    size_t k=0;
    while(q->n&&k<budget){out[k++]=q->a[q->head];q->head=(q->head+1)%8;--q->n;}
    return k;
}

int main(void)
{
for(size_t h=0;h<8;h++)for(size_t n=0;n<=8;n++)for(size_t b=0;b<=8;b++){
    Ring q={.head=h,.n=n};uint8_t o[8]={0};for(size_t i=0;i<n;i++)q.a[(h+i)%8]=(uint8_t)(i+1);
    size_t k=drain(&q,o,b);assert(k==(n<b?n:b)&&q.n==n-k);for(size_t i=0;i<k;i++)assert(o[i]==i+1);}
puts("648 head/count/budget cases: PASS");
return 0;
}
