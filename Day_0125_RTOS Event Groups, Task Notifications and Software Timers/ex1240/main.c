#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<6561;++h)
    {
        Box b=
        {
            0
        };
        bool full=false;
        uint32_t v=0;
        unsigned code=h;
        for(unsigned i=0;i<8;++i)
        {
            unsigned op=code%3;
            code/=3;
            if(op<2)
            {
                bool ok=!full||op==1;
                assert(notify(&b,i,op==1)==ok);
                if(ok)
                {
                    full=true;
                    v=i;
                }
            }
            else
            {
                uint32_t out=99;
                assert(receive(&b,&out)==full);
                assert(out==(full?v:99U));
                full=false;
            }
            assert(b.pending==full);
            if(full)assert(b.value==v);
        }
    }
    puts("52488 mailbox steps: PASS");
    return 0;
}
