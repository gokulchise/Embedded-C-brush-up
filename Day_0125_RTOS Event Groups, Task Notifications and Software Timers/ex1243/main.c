#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    Timer t=
    {
        0
    };
    for(uint32_t i=1;i<=1000;++i)
    {
        uint32_t token=0;
        assert(arm(&t,&token)&&token==i);
        assert(!expire(&t,token-1));
        if(i%2)
        {
            cancel(&t);
            assert(!expire(&t,token));
        }
        else
        {
            assert(expire(&t,token));
            assert(!expire(&t,token));
        }
    }
    t.gen=UINT32_MAX;
    uint32_t token=42;
    assert(!arm(&t,&token)&&token==42);
    puts("1000 timer generations; stale expiry: PASS");
    return 0;
}
