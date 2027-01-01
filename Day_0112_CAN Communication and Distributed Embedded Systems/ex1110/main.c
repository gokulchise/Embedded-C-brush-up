#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned a=0;a<32;a++)for(unsigned b=0;b<32;b++)for(unsigned c=0;c<32;c++)
    {
        uint16_t ids[3]=
        {
            (uint16_t)a,(uint16_t)b,(uint16_t)c
        } ;
        int expect=a<=b&&a<=c?0:b<=c?1:2;
        assert(choose(ids,3)==expect);
    }
    puts("32768 arbitration triples: PASS");
    return 0;
}
