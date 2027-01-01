#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    Flags f=
    {
        0
    };
    for(unsigned a=0;a<256;a++)for(unsigned b=0;b<256;b++)
    {
        raise_flags(&f,a);
        raise_flags(&f,b);
        assert(take(&f)==(a|b));
        assert(take(&f)==0);
    }
    puts("65536 event-mask pairs: PASS");
}
