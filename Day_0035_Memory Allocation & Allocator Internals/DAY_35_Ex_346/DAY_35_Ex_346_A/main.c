#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "allocator.h"
int main(void)
{
    Allocator a={0}; Handle h[16];
    for(size_t i=0;i<16;++i){assert(Alloc_Reserve(&a,1,&h[i]));assert(h[i].offset==i*8U);}
    Handle large={999,999};assert(!Alloc_Reserve(&a,8,&large)&&large.offset==999);
    for(size_t i=0;i<16;i+=2)assert(Alloc_Release(&a,h[i]));
    assert(Alloc_Valid(&a));assert(!Alloc_Reserve(&a,16,&large));
    assert(Alloc_Release(&a,h[1]));assert(!Alloc_Release(&a,h[1]));
    assert(Alloc_Reserve(&a,17,&large)&&large.offset==0&&large.size==17);
    uint8_t *p=Alloc_Data(&a,large);assert(p);memset(p,42,large.size);
    assert(!Alloc_Data(&a,(Handle){8,17}));assert(!Alloc_Release(&a,(Handle){0,16}));
    assert(Alloc_Release(&a,large));assert(!Alloc_Data(&a,large));
    for(size_t i=3;i<16;i+=2)assert(Alloc_Release(&a,h[i]));
    assert(Alloc_Reserve(&a,128,&large)&&large.offset==0);
    assert(Alloc_Release(&a,large));assert(Alloc_Valid(&a));
    a.tags[3]=255;assert(!Alloc_Valid(&a));assert(!Alloc_Reserve(&a,1,&large));
    puts("128-byte arena: full, fragmentation, reuse, invalid handles and metadata corruption: PASS");
}

