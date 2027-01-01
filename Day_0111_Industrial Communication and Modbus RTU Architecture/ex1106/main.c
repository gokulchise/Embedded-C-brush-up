#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    unsigned checks=0;
    for(unsigned unit=0;unit<3;unit++)for(unsigned fn=2;fn<=6;fn++)for(unsigned addr=0;addr<6;addr++)for(unsigned v=0;v<8;v++)
    {
        Server s=
        {
            {
                10,20,30,40
            }
        } ;
        uint8_t a[8]=
        {
            (uint8_t)unit,(uint8_t)fn,0,(uint8_t)addr,0,(uint8_t)v,0,0
        } ,o[13];
        uint16_t c=crc(a,6);
        a[6]=(uint8_t)c;
        a[7]=(uint8_t)(c>>8);
        size_t n=handle(&s,a,8,o);
        if(unit==2||(!unit&&fn!=6))assert(n==0);
        else if(fn==6&&addr<4)
        {
            assert(s.regs[addr]==v);
            assert(n==(unit?8U:0U));
        }
        else if(!unit)assert(!n);
        else if(fn==3&&addr<4&&v&&v<=4-addr)
        {
            assert(n==5+2*v&&o[2]==2*v);
            for(unsigned i=0;i<v;i++)assert(o[4+2*i]==10*(addr+i+1));
        }
        else assert(n==5&&(o[1]&128U));
        if(n)assert(crc(o,n)==0);
        a[7]^=1;
        Server old=s;
        assert(handle(&s,a,8,o)==0&&memcmp(s.regs,old.regs,sizeof s.regs)==0);
        checks++;
    }
    printf("%u requests plus CRC rejection checks: PASS\n",checks);
    return 0;
}
