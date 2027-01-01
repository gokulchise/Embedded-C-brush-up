#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(uint32_t d=1;d<=32;++d)for(uint32_t age=0;age<64;++age)
    {
        Timer t=
        {
            0
        };
        uint32_t start=UINT32_MAX-15U;
        assert(arm(&t,start,d));
        assert(poll(&t,start+age)==(age>=d));
        if(age<d)assert(poll(&t,start+d));
        assert(!poll(&t,start+d+64U));
        assert(arm(&t,start,d));
        cancel(&t);
        assert(!poll(&t,start+d));
    }
    puts("2048 one-shot timer cases; rollover: PASS");
    return 0;
}
