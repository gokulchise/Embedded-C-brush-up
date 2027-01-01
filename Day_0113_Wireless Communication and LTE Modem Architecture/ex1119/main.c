#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned a=0;a<100;++a) for(unsigned b=0;b<100;++b){
        char line[32]; snprintf(line,sizeof line,"+CSQ: %u,%u",a,b);
        unsigned r=1000, v=1000; bool ok=(a<=31||a==99)&&(b<=7||b==99);
        assert(csq(line,&r,&v)==ok); assert(r==(ok?a:1000) && v==(ok?b:1000));
    }
    unsigned a=0,b=0; assert(!csq("+CSQ: 1,2x",&a,&b));
    puts("10000 signal-quality pairs: PASS");
    return 0;
}
