#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(unsigned id=0;id<4;++id)for(unsigned k=0;k<256;++k)
    {Frame f={0};Reading r={(uint16_t)k,(uint16_t)(4095U-k),42};assert(freeze(&f,id,&r));r.voltage=0;r.tick=99;assert(f.reading.voltage==k&&f.reading.tick==42);assert(!freeze(&f,id,&r));}
    Frame f={0};Reading r={4096,0,0};assert(!freeze(&f,0,&r)&&!f.valid);
    puts("1024 freeze frames; snapshot isolation: PASS");
    return 0;
}
