#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned v=0;v<16;++v) for(unsigned x=0;x<8;++x) assert(may_feed(v,(x&1)!=0,(x&2)!=0,(x&4)!=0)==(v==7&&x==3));
    puts("128 cross-service health decisions: PASS");
    return 0;
}
