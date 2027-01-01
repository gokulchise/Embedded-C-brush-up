#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned r=0;r<256;++r) for(unsigned c=0;c<256;++c)
        assert(allowed(r,c)==(r<3 && c<=r));
    puts("65536 role/command pairs: PASS");
    return 0;
}
