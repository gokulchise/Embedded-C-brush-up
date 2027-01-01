#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    Buffers b=
    {
        0
    };
    for(unsigned k=0;k<1000;k++)
    {
        unsigned i=k%2;
        uint16_t v=0;
        assert(!publish(&b,i,0));
        assert(begin(&b,i));
        assert(!begin(&b,i));
        assert(publish(&b,i,(uint16_t)k));
        assert(!begin(&b,i));
        assert(acquire(&b,i,&v)&&v==k);
        assert(!acquire(&b,i,&v));
        assert(release(&b,i));
    }
    puts("1000 buffer handoffs: PASS");
}
