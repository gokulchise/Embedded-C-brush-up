#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    uint8_t a[8];
    unsigned checks=0;
    for(unsigned u=0;u<=248;u++) for(unsigned q=0;q<=126;q++)
    {
        bool ok=u>=1&&u<=247&&q>=1&&q<=125;
        assert(build(u,0,q,a)==ok);
        if(ok)assert(a[0]==u&&a[1]==3&&a[5]==q);
        checks++;
    }
    assert(!build(1,65535,2,a));
    printf("%u request cases: PASS\n",checks);
    return 0;
}
