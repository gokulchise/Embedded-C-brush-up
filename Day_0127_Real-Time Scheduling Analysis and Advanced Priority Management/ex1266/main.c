#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    unsigned tested=0,accepted=0;
    for(unsigned a=1;a<=5;++a)for(unsigned b=1;b<=5;++b)for(unsigned c=1;c<=5;++c)for(unsigned x=0;x<8;++x)for(unsigned y=0;y<8;++y)
    {
        Task t[3]=
        {
            {
                1,a,a,x&1U
            },
            {
                1,b,b,(x>>1)&1U
            },
            {
                1,c,c,(x>>2)&1U
            }
        };
        for(unsigned i=0;i<3;++i)if(y&(1U<<i))t[i].c=t[i].d;
        unsigned r[3]=
        {
            99,99,99
        },ref[3]=
        {
            0
        };
        bool ok=true;
        for(unsigned i=0;i<3;++i)
        {
            for(unsigned z=1;z<=t[i].d;++z)
            {
                unsigned load=t[i].c+t[i].b;
                for(unsigned j=0;j<i;++j)for(unsigned k=0;k<z;k+=t[j].t)load+=t[j].c;
                if(load<=z)
                {
                    ref[i]=z;
                    break;
                }
            }
            if(!ref[i])ok=false;
        }
        assert(analyze(t,r)==ok);
        for(unsigned i=0;i<3;++i)assert(r[i]==(ok?ref[i]:99U));
        ++tested;
        if(ok)++accepted;
    }
    Task example[3]=
    {
        {
            1,3,3,0
        },
        {
            2,5,5,0
        },
        {
            1,7,7,0
        }
    };
    unsigned r[3];
    assert(analyze(example,r)&&r[0]==1&&r[1]==3&&r[2]==5);
    printf("%u task sets; %u admitted; example R=1,3,5: PASS\n",tested,accepted);
    return 0;
}
