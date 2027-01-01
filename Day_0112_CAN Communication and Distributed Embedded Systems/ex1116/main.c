#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    unsigned checks=0;
    for(unsigned a=0;a<256;a++)for(unsigned b=0;b<256;b++)for(unsigned age=0;age<2;age++)
    {
        Service s=
        {
            0
        } ;
        uint32_t t=UINT32_MAX-4;
        Frame f=
        {
            .id=0x181,.len=3,.data=
            {
                (uint8_t)a,0,42
            }
        } ;
        assert(receive(&s,f,t));
        f.data[0]=(uint8_t)b;
        f.data[2]=99;
        unsigned d=(b+256-a)%256;
        uint32_t now=t+(age?10U:3U);
        bool ok=age||(d>0&&d<128);
        assert(receive(&s,f,now)==ok);
        uint16_t out=0;
        assert(latest(&s,1,now,&out)&&out==(ok?99:42));
        assert(!latest(&s,0,now,&out));
        f.len=2;
        assert(!receive(&s,f,now));
        assert(latest(&s,1,now,&out)&&out==(ok?99:42));
        assert(!latest(&s,1,now+10,&out));
        checks++;
    }
    printf("%u receive/sequence/expiry scenarios: PASS\n",checks);
    return 0;
}
