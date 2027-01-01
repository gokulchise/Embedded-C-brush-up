#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned i=0;i<65536U;++i){uint8_t b[]={0x40,2,(uint8_t)(i>>8),(uint8_t)i};uint16_t v=99;assert(ack(b,4,&v)==(i!=0));assert(v==(i?i:99));assert(!ack(b,3,&v));}puts("65536 PUBACK identifiers: PASS");
    return 0;
}
