#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    const unsigned periods[3]=
    {
        3,5,7
    };
    unsigned checks=0;
    for(unsigned h=0;h<46656;++h)
    {
        Kernel k;
        init(&k,UINT32_MAX-3U);
        unsigned code=h,age[3]=
        {
            0
        },pending[3]=
        {
            0
        };
        for(unsigned j=0;j<6;++j)
        {
            unsigned op=code%6;
            code/=6;
            uint32_t dt=0;
            if(op==0)dt=1;
            else if(op==1)dt=4;
            else if(op==2)
            {
                unsigned r=8;
                if(k.leases||pending[0]||pending[1]||pending[2])r=0;
                else
                {
                    for(unsigned i=0;i<3;++i)if(periods[i]-age[i]<r)r=periods[i]-age[i];
                    r=r>1?r-1:0;
                }
                assert(plan(&k)==r);
                dt=r;
            }
            else if(op==3)
            {
                for(unsigned i=0;i<3;++i)
                {
                    assert(take(&k,i)==pending[i]);
                    pending[i]=0;
                }
            }
            else if(op==4)k.leases=1;
            else k.leases=0;
            assert(advance(&k,dt));
            for(uint32_t t=0;t<dt;++t)for(unsigned i=0;i<3;++i)
            {
                if(++age[i]==periods[i])
                {
                    age[i]=0;
                    ++pending[i];
                }
            }
            for(unsigned i=0;i<3;++i)assert(k.now-k.phase[i]==age[i]&&k.pending[i]==pending[i]);
            ++checks;
        }
    }
    Kernel k;
    init(&k,0);
    k.pending[0]=UINT32_MAX;
    assert(advance(&k,3)&&k.pending[0]==UINT32_MAX);
    printf("46656 histories; %u tickless scheduler states: PASS\n",checks);
    return 0;
}
