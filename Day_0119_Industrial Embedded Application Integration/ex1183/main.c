#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned x=0;x<8;++x) { const Output ref[]={NONE,FILL,DRAIN,NONE,NONE,NONE,NONE,NONE};
        assert(select_output((x&1)!=0,(x&2)!=0,(x&4)!=0)==ref[x]); }
    puts("8 actuator combinations: PASS");
    return 0;
}
