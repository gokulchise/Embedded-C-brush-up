#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Early-exit threshold detection */
static size_t first(const int16_t *a,size_t n,int16_t limit,size_t *probes){
    *probes=0;
    for(size_t i=0;i<n;i++){++*probes;if(a[i]>limit)return i;}
    return n;
}

int main(void)
{
int16_t a[32]={0}; size_t p;
for(size_t i=0;i<32;i++){a[i]=10;assert(first(a,32,5,&p)==i&&p==i+1);a[i]=0;}
assert(first(a,32,5,&p)==32&&p==32);
puts("33 threshold positions; PASS");
return 0;
}
