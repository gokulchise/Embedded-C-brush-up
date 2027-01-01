#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    for (unsigned v=0;v<4096;++v) {
        uint8_t a[5]={1,(uint8_t)(v>>8),(uint8_t)v,0,25}; Config c={0};
        assert(migrate(a,3,&c)&&c.threshold==v&&c.period==10);
        a[0]=2; assert(migrate(a,5,&c)&&c.period==25&&c.threshold==v);
        a[0]=3; assert(!migrate(a,5,&c)&&c.period==25);
    }
    puts("8192 successful migrations; 4096 unknown versions rejected: PASS");
    return 0;
}
