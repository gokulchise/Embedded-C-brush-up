#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(unsigned h=0;h<256;++h)
    {Control c={0};bool critical=false;unsigned warnings=0;
     for(unsigned i=0;i<8;++i){bool b=(h&(1U<<i))!=0;event(&c,b);critical|=b;if(!b)++warnings;assert(c.mode==(critical||warnings>=3?LOCKED:DEGRADED));}
     assert(!reset(&c,false,true));assert(!reset(&c,true,false));assert(reset(&c,true,true)&&c.mode==NORMAL);}
    puts("256 escalation histories; authorized reset: PASS");
    return 0;
}
