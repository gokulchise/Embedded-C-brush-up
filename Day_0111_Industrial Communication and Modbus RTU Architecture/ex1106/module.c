#include "module.h"
#include <string.h>
uint16_t crc(const uint8_t *a, size_t n)
{
    uint16_t c=0xFFFF;
    for(size_t i=0;i<n;i++)
    {
        c ^= a[i];
        for(unsigned j=0;j<8;j++) c=(uint16_t)((c>>1)^((c&1U)?0xA001U:0U));
    }
    return c;
}
static size_t seal(uint8_t *out,size_t n)
{
    uint16_t c=crc(out,n);
    out[n]=(uint8_t)c;
    out[n+1]=(uint8_t)(c>>8);
    return n+2;
}
size_t handle(Server *s,const uint8_t *a,size_t n,uint8_t out[13])
{
    if(!s||!a||!out||n<4||n>256||crc(a,n)!=0||(a[0]!=1&&a[0]!=0))return 0;
    bool broadcast=a[0]==0;
    uint8_t fn=a[1],err=0;
    if(broadcast&&fn!=6)return 0;
    if(fn!=3&&fn!=6)err=1;
    else if(n!=8)err=3;
    else
    {
        unsigned addr=((unsigned)a[2]<<8)|a[3];
        unsigned v=((unsigned)a[4]<<8)|a[5];
        if(fn==3)
        {
            if(!v||v>125)err=3;
            else if(addr>=4||v>4-addr)err=2;
            else
            {
                out[0]=1;
                out[1]=3;
                out[2]=(uint8_t)(2*v);
                for(unsigned i=0;i<v;i++)
                {
                    out[3+2*i]=(uint8_t)(s->regs[addr+i]>>8);
                    out[4+2*i]=(uint8_t)s->regs[addr+i];
                }
                return seal(out,3+2*v);
            }
        }
        else if(addr>=4)err=2;
        else
        {
            s->regs[addr]=(uint16_t)v;
            if(broadcast)return 0;
            memcpy(out,a,6);
            return seal(out,6);
        }
    }
    if(broadcast)return 0;
    out[0]=1;
    out[1]=(uint8_t)(fn|128U);
    out[2]=err;
    return seal(out,3);
}
