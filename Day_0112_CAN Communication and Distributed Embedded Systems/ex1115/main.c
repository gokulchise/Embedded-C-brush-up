#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned a=0;a<256;a++)for(unsigned b=0;b<256;b++)
    {
        Tracker t=
        {
            0
        } ;
        assert(accept(&t,(uint8_t)a));
        unsigned d=(b+256-a)%256;
        assert(accept(&t,(uint8_t)b)==(d>0&&d<128));
        assert(t.missed==(d>0&&d<128?d-1:0));
    }
    Tracker t=
    {
        true,1,UINT32_MAX-1
    } ;
    assert(accept(&t,5)&&t.missed==UINT32_MAX);
    puts("65536 sequence pairs; saturation: PASS");
    return 0;
}
