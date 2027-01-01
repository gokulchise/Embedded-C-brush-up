#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(uint32_t p=1;p<=32;++p)for(uint32_t age=0;age<256;++age)
    {
        Timer t=
        {
            UINT32_MAX-10U,p
        };
        uint32_t start=t.phase,ref=0,left=age;
        while(left>=p)
        {
            left-=p;
            ++ref;
        }
        assert(poll(&t,start+age)==ref&&t.phase==start+age-left);
        assert(!poll(&t,start+age));
    }
    puts("8192 periodic timer cases: PASS");
    return 0;
}
