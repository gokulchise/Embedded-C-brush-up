#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned r=0;r<4096;r++)for(unsigned s=0;s<16;s++)
    {
        Frame f;
        uint8_t seq;
        uint16_t raw;
        assert(encode((uint8_t)s,(uint16_t)r,&f)&&decode(f,&seq,&raw)&&seq==s&&raw==r);
        f.data[1]=16;
        raw=999;
        assert(!decode(f,&seq,&raw)&&raw==999);
    }
    puts("65536 payload round trips and invalid range checks: PASS");
    return 0;
}
