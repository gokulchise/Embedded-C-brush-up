#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Rolling bounded histogram */
typedef struct { uint8_t a[8],hist[4];size_t head,n; } Hist;
static bool feed(Hist *h,uint8_t x){
    if(x>=4)return false;
    if(h->n==8)--h->hist[h->a[h->head]];else ++h->n;
    h->a[h->head]=x;h->head=(h->head+1)%8;++h->hist[x];return true;
}

int main(void)
{
Hist h={0};uint8_t stream[100];
for(size_t i=0;i<100;i++){stream[i]=(uint8_t)((i*i+i/3)%4);assert(feed(&h,stream[i]));
    unsigned ref[4]={0};for(size_t j=i+1>8?i+1-8:0;j<=i;j++)++ref[stream[j]];
    for(size_t j=0;j<4;j++)assert(h.hist[j]==ref[j]);}
assert(!feed(&h,4));puts("400 histogram bin comparisons: PASS");
return 0;
}
