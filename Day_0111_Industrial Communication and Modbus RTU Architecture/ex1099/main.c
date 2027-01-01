#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    uint8_t a[]=
    {
        1,3,2,0,0,0,0
    } ;
    uint16_t out;
    for(unsigned i=0;i<256;i++)
    {
        a[4]=(uint8_t)i;
        uint16_t c=crc(a,5);
        a[5]=(uint8_t)c;
        a[6]=(uint8_t)(c>>8);
        assert(decode(a,7,1,1,&out)&&out==i);
        for(unsigned b=0;b<56;b++)
        {
            a[b/8]^=(uint8_t)(1U<<(b%8));
            out=999;
            assert(!decode(a,7,1,1,&out)&&out==999);
            a[b/8]^=(uint8_t)(1U<<(b%8));
        }
    }
    puts("256 responses; 14336 bit mutations: PASS");
    return 0;
}
