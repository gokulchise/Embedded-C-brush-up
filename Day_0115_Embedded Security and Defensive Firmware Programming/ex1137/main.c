#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for (size_t n=0; n<64; ++n)
        for (size_t w=1; w<=16; ++w)
            for (size_t h=0; h<8; ++h) {
                size_t v=0;
                assert(extent(n,w,h,&v) && v==n*w+h);
            }
    size_t v=42;
    assert(!extent(SIZE_MAX,2,0,&v) && v==42);
    assert(!extent(1,1,SIZE_MAX,&v) && v==42);
    assert(extent(SIZE_MAX,1,0,&v) && v==SIZE_MAX);
    puts("8192 small extent cases; SIZE_MAX boundaries: PASS");
    return 0;
}
