#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<256;++h)
    {
        Sem s=
        {
            0
        };
        bool ref=false;
        for(unsigned j=0;j<8;++j)
        {
            if(h&(1U<<j))
            {
                give(&s);
                ref=true;
            }
            else
            {
                assert(take(&s)==ref);
                ref=false;
            }
            assert(s.pending==ref);
        }
    }
    puts("2048 binary semaphore steps: PASS");
    return 0;
}
