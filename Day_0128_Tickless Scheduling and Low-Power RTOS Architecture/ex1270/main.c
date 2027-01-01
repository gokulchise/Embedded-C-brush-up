#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(uint32_t a=0;a<16;++a)for(uint32_t b=0;b<16;++b)for(uint32_t c=0;c<16;++c)for(uint32_t g=0;g<16;++g)
    {
        uint32_t r=0;
        while(r+1+g<=a&&r+1+g<=b&&r+1+g<=c)++r;
        assert(cap(a,b,c,g)==r);
    }
    puts("65536 sleep cap cases: PASS");
    return 0;
}
