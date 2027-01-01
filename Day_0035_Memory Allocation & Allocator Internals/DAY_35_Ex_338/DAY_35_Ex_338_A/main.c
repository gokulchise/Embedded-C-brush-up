#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static bool round_size(size_t n,size_t a,size_t *out)
{
    if(!out || !n || !a || (a&(a-1U))) return false;
    size_t rem=n&(a-1U), add=rem?a-rem:0U;
    if(n>SIZE_MAX-add)return false;
    *out=n+add;return true;
}
int main(void){size_t bytes=0;assert(round_size(100,64,&bytes) && bytes==128);assert(!round_size(SIZE_MAX,64,&bytes) && bytes==128);assert(!round_size(1,3,&bytes));void *p=aligned_alloc(64,bytes);assert(p);assert((uintptr_t)p%64U==0U);memset(p,0,bytes);free(p);printf("Requested=100 Allocated=%zu Alignment=64; PASS\n",bytes);}

