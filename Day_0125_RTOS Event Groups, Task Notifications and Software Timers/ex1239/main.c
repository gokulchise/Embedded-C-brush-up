#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<6561;++h)
    {
        Notify n=
        {
            0
        };
        uint32_t ref=0;
        unsigned code=h;
        for(unsigned i=0;i<8;++i)
        {
            unsigned op=code%3;
            code/=3;
            if(!op)
            {
                give(&n);
                ++ref;
            }
            else
            {
                assert(take(&n,op==2)==ref);
                if(ref)ref=op==2?0:ref-1;
            }
            assert(n.count==ref);
        }
    }
    Notify n=
    {
        UINT32_MAX
    };
    give(&n);
    assert(n.count==UINT32_MAX);
    puts("52488 notification steps; saturation: PASS");
    return 0;
}
