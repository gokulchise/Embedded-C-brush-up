#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
int main(void)
{
    for(unsigned v=0;v<256;++v)
    {
        Buffer b=
        {
            .held=true
        };
        memset(b.data,(int)v,sizeof b.data);
        assert(release(&b)&&!b.held);
        for(unsigned i=0;i<16;++i)assert(b.data[i]==0);
        assert(!release(&b));
    }
    puts("256 buffer clearing cases: PASS");
    return 0;
}
