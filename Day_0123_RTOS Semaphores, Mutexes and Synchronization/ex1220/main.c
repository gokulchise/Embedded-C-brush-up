#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<4096;++h)
    {
        Mutex m=
        {
            0
        };
        int owner=-1;
        unsigned depth=0,code=h;
        for(unsigned j=0;j<6;++j)
        {
            unsigned op=code%4;
            code/=4;
            unsigned id=op%2;
            bool ok;
            if(op<2)
            {
                ok=depth<4&&(owner<0||owner==(int)id);
                assert(lock(&m,id)==ok);
                if(ok)
                {
                    owner=(int)id;
                    ++depth;
                }
            }
            else
            {
                ok=depth&&owner==(int)id;
                assert(unlock(&m,id)==ok);
                if(ok&&!--depth)owner=-1;
            }
            assert(m.depth==depth&&m.owner==(unsigned)(owner+1));
        }
    }
    puts("24576 recursive mutex steps: PASS");
    return 0;
}
