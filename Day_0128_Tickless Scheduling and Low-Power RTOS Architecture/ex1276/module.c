#include "module.h"
#include <string.h>
static const uint32_t periods[3]=
{
    3,5,7
};
void init(Kernel *k,uint32_t now)
{
    *k=(Kernel)
    {
        .now=now,.phase=
        {
            now,now,now
        }
    };
}
uint32_t plan(const Kernel *k)
{
    if(!k||k->leases)return 0;
    uint32_t best=8;
    for(unsigned i=0;i<3;++i)
    {
        uint32_t age=k->now-k->phase[i];
        if(k->pending[i]||age>=periods[i])return 0;
        uint32_t left=periods[i]-age;
        if(left<best)best=left;
    }
    return best>1?best-1:0;
}
bool advance(Kernel *k,uint32_t elapsed)
{
    if(!k||elapsed>1000)return false;
    k->now+=elapsed;
    for(unsigned i=0;i<3;++i)
    {
        uint32_t n=(k->now-k->phase[i])/periods[i];
        k->phase[i]+=n*periods[i];
        k->pending[i]=n>UINT32_MAX-k->pending[i]?UINT32_MAX:k->pending[i]+n;
    }
    return true;
}
uint32_t take(Kernel *k,unsigned id)
{
    if(!k||id>=3)return 0;
    uint32_t n=k->pending[id];
    k->pending[id]=0;
    return n;
}
