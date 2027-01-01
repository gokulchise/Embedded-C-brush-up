#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<4096;++h)
    {
        Mailbox m=
        {
            0
        };
        int ref=-1;
        uint32_t lost=0;
        for(unsigned j=0;j<12;++j)
        {
            if(h&(1U<<j))
            {
                if(ref>=0)++lost;
                ref=(int)j;
                publish(&m,(uint16_t)j);
            }
            else
            {
                uint16_t v=999;
                assert(take(&m,&v)==(ref>=0));
                assert(v==(ref>=0?(uint16_t)ref:999U));
                ref=-1;
            }
            assert(m.full==(ref>=0)&&m.lost==lost);
        }
    }
    Mailbox m=
    {
        .full=true,.lost=UINT32_MAX
    };
    publish(&m,1);
    assert(m.lost==UINT32_MAX);
    puts("49152 mailbox steps; saturation: PASS");
    return 0;
}
