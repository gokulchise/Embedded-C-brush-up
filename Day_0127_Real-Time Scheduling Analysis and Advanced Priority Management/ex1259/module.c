#include "module.h"
#include <string.h>
bool response(unsigned c,unsigned b,unsigned d,unsigned hc,unsigned ht,unsigned *out)
{
    if(!out||!c||!d||d>1000||c>d||b>d-c||!hc||hc>ht||ht>1000)return false;
    unsigned r=c+b;
    for(;;)
    {
        unsigned next=c+b+(r/ht+(r%ht!=0))*hc;
        if(next>d)return false;
        if(next==r)
        {
            *out=r;
            return true;
        }
        r=next;
    }
}
