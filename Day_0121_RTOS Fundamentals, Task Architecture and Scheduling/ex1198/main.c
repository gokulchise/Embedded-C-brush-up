#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned m=0;m<512;++m) { int ref=-1; if(m<256) for(int i=7;i>=0;--i) if(m&(1U<<(unsigned)i)) ref=i; assert(select_ready(m)==ref); }
    puts("512 ready masks: PASS");
    return 0;
}
