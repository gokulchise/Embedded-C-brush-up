#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned mask=0;mask<8;++mask)for(uint32_t a=0;a<8;++a)for(uint32_t b=0;b<8;++b)for(uint32_t c=0;c<8;++c)
    {
        uint32_t now=2;
        Timer t[3]=
        {
            {
                (mask&1U)!=0,now-a,4
            },
            {
                (mask&2U)!=0,now-b,6
            },
            {
                (mask&4U)!=0,now-c,7
            }
        };
        uint32_t v=99,ref=0;
        if(mask)
        {
            for(;;++ref)
            {
                bool due=false;
                for(unsigned i=0;i<3;++i)if(t[i].armed&&now+ref-t[i].stamp>=t[i].delay)due=true;
                if(due)break;
            }
        }
        assert(earliest(t,now,&v)==(mask!=0));
        assert(v==(mask?ref:99U));
    }
    puts("4096 wake deadline cases: PASS");
    return 0;
}
