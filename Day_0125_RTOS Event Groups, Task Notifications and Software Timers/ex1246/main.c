#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    unsigned checks=0;
    for(unsigned h=0;h<15625;++h)
    {
        Service s=
        {
            0
        };
        unsigned code=h;
        uint32_t now=UINT32_MAX-3U;
        unsigned remaining[3]=
        {
            0
        },period[3]=
        {
            0
        },count[3]=
        {
            0
        };
        bool repeat[3]=
        {
            false
        };
        for(unsigned j=0;j<6;++j)
        {
            unsigned op=code%5;
            code/=5;
            unsigned id=j%3;
            if(op<2)
            {
                unsigned p=id+1;
                assert(arm(&s,id,now,p,op==1));
                remaining[id]=period[id]=p;
                repeat[id]=op==1;
            }
            else if(op==2)
            {
                cancel(&s,id);
                remaining[id]=0;
            }
            else if(op==3)
            {
                now+=4U;
                poll(&s,now);
                for(unsigned k=0;k<4;++k)for(unsigned i=0;i<3;++i)if(remaining[i]&&!--remaining[i])
                {
                    ++count[i];
                    if(repeat[i])remaining[i]=period[i];
                }
            }
            else
            {
                assert(take(&s,id)==count[id]);
                count[id]=0;
            }
            for(unsigned i=0;i<3;++i)
            {
                assert(s.timer[i].active==(remaining[i]!=0));
                assert(s.timer[i].count==count[i]);
            }
            ++checks;
        }
    }
    Service s=
    {
        0
    };
    assert(arm(&s,0,0,1,true));
    s.timer[0].count=UINT32_MAX-1U;
    poll(&s,5);
    assert(take(&s,0)==UINT32_MAX);
    printf("15625 histories; %u timer service states; saturation: PASS\n",checks);
    return 0;
}
