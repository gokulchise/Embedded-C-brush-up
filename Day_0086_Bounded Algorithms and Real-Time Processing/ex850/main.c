#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Saturating token-bucket admission */
typedef struct { uint32_t last,tokens; } Bucket;
static bool admit(Bucket *b,uint32_t now,uint32_t cost){
    uint32_t dt=now-b->last;b->last=now;
    uint64_t t=(uint64_t)b->tokens+2ULL*dt;
    b->tokens=t>10?10:(uint32_t)t;
    if(cost>b->tokens)return false;
    b->tokens-=cost;return true;
}

int main(void)
{
Bucket b={UINT32_MAX-1,0};assert(admit(&b,1,6)&&b.tokens==0);
assert(!admit(&b,1,1));assert(admit(&b,100,9)&&b.tokens==1);
assert(!admit(&b,100,2)&&b.tokens==1);puts("Refill, saturation and tick wrap: PASS");
return 0;
}
