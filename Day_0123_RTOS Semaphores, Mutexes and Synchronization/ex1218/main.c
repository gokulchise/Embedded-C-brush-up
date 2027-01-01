#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned n=0;n<=8;++n) for(unsigned h=0;h<256;++h)
    {
        Sem s=
        {
            n
        };
        int ref=(int)n;
        for(unsigned j=0;j<8;++j)
        {
            if(h&(1U<<j))
            {
                assert(give(&s)==(ref<8));
                if(ref<8)++ref;
            }
            else
            {
                assert(take(&s)==(ref>0));
                if(ref>0)--ref;
            }
            assert(s.count==(unsigned)ref);
        }
    }
    puts("18432 counting semaphore steps: PASS");
    return 0;
}
