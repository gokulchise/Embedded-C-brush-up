#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned m=0;m<256;++m) { unsigned id=99,ref=99; if(m<16) for(unsigned i=0;i<4;++i) if(m&(1U<<i)) ref=i;
        assert(primary(m,&id)==(ref!=99)); assert(id==ref); }
    puts("256 fault masks: PASS");
    return 0;
}
