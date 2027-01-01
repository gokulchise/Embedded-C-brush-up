#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned i=0;i<10;++i){char s[20]; snprintf(s,sizeof s,"+CEREG: %u",i); bool r=true; assert(registration(s,&r)==(i<6)); assert(r==(i>=6||i==1||i==5));}
    bool r=false; assert(!registration("+CEREG: 2,1",&r)&&!r);
    puts("10 status digits and query rejection: PASS");
    return 0;
}
