#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(uint32_t d=0;d<65536;++d){Meta m[2]={{true,(uint16_t)(65535U+d),0},{true,65535,0}};int ref=d==32768?-2:d<32768?0:1;assert(recover(m)==ref);}
    Meta m[2]={{true,0,0},{true,0,1}};assert(recover(m)==-2);m[0].valid=false;assert(recover(m)==1);m[1].valid=false;assert(recover(m)==-1);puts("65536 generation distances; conflict and invalid copies: PASS");
    return 0;
}
