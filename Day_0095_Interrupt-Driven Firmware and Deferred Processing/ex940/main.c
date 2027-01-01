#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    Ring r=
    {
        0
    };
    uint16_t x=0;
    for(unsigned j=0;j<1000;j++)
    {
        for(unsigned i=0;i<7;i++)assert(push(&r,(uint16_t)i));
        assert(!push(&r,99));
        for(unsigned i=0;i<7;i++)
        {
            assert(pop(&r,&x));
            assert(x==i);
        }
        assert(!pop(&r,&x));
        assert(x==6);
    }
    puts("1000 fill/drain cycles; 7000 FIFO values: PASS");
}
