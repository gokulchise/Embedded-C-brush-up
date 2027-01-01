#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
int main(void)
{
    unsigned checks=0;
    for(unsigned h=0;h<46656;++h)
    {
        Pool p=
        {
            0
        };
        Token last[3]=
        {
            {
                0,0
            },
            {
                1,0
            },
            {
                2,0
            }
        };
        State r[3]=
        {
            FREE,FREE,FREE
        };
        uint32_t gen[3]=
        {
            0
        };
        unsigned code=h;
        for(unsigned j=0;j<6;++j)
        {
            unsigned op=code%6;
            code/=6;
            if(op<3)
            {
                unsigned i=0;
                while(i<3&&r[i]!=FREE)++i;
                Token t=
                {
                    99,99
                };
                assert(take(&p,&t)==(i<3));
                if(i<3)
                {
                    r[i]=OWNED;
                    ++gen[i];
                    assert(t.id==i&&t.gen==gen[i]);
                    last[i]=t;
                }
            }
            else if(op==3)
            {
                unsigned i=j%3;
                bool ok=r[i]==OWNED;
                assert(release(&p,last[i])==ok);
                if(ok)r[i]=FREE;
            }
            else if(op==4)
            {
                unsigned i=j%3;
                if(r[i]==OWNED)
                {
                    p.slots[i].low=0;
                    r[i]=QUARANTINED;
                }
                assert(!audit(&p,last[i]));
            }
            else
            {
                unsigned i=j%3;
                Token stale=
                {
                    i,0
                };
                assert(!release(&p,stale));
            }
            for(unsigned i=0;i<3;++i)assert(p.slots[i].state==r[i]&&p.slots[i].gen==gen[i]);
            ++checks;
        }
    }
    Pool p=
    {
        0
    };
    Token t;
    assert(take(&p,&t));
    p.slots[t.id].high=0;
    assert(!release(&p,t)&&p.slots[t.id].state==QUARANTINED);
    assert(take(&p,&t)&&t.id==1);
    printf("46656 histories; %u stack pool states: PASS\n",checks);
    return 0;
}
