#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(uint32_t d=1;d<=16;++d)for(uint32_t t=0;t<32;++t)for(unsigned sig=0;sig<2;++sig)
    {
        Sem s=
        {
            0
        };
        uint32_t start=UINT32_MAX-4U;
        assert(begin(&s,start,d)==WAIT);
        if(sig)give(&s);
        Result r=t>=d?TIMEOUT:sig?ACQUIRED:WAIT;
        assert(poll(&s,start+t)==r);
        assert(s.waiting==(r==WAIT));
        assert(s.credit==(sig&&r!=ACQUIRED));
    }
    puts("1024 timed wait cases including rollover: PASS");
    return 0;
}
