#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static unsigned probe(unsigned k,unsigned p)
{
    unsigned step=2U*((k/8U)%4U)+1U;
    return (k%8U+p*step)%8U;
}
int main(void)
{
    for(unsigned k=0;k<256;++k)
    {
        unsigned seen=0;
        for(unsigned p=0;p<8;++p)
        {
            unsigned bit=1U<<probe(k,p);
            assert(!(seen&bit));
            seen|=bit;
        }
        assert(seen==255);
    }
    puts("256 keys; all 8 buckets visited exactly once: PASS");
}
