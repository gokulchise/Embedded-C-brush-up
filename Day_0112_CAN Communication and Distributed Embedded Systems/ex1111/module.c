#include "module.h"
#include <string.h>
bool timing(uint32_t clock,uint32_t bitrate,Timing *out)
{
    if(!out||!clock||!bitrate)return false;
    Timing best=
    {
        0
    } ;
    unsigned error=UINT32_MAX;
    for(unsigned a=1;a<=16;a++)for(unsigned b=1;b<=8;b++)
    {
        unsigned tq=1+a+b;
        uint64_t den=(uint64_t)bitrate*tq;
        if(clock%den)continue;
        uint64_t p=clock/den;
        if(!p||p>1024)continue;
        unsigned sp=(1000U*(1+a)+tq/2)/tq;
        unsigned e=sp>875?sp-875:875-sp;
        if(e<error)
        {
            error=e;
            best=(Timing)
            {
                (unsigned)p,a,b
            } ;
        }
    }
    if(!best.prescaler)return false;
    *out=best;
    return true;
}
