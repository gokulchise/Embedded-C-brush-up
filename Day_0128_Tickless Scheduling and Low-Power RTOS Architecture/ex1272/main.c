#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned h=0;h<256;++h)
    {
        Idle s=
        {
            0
        };
        uint32_t tok=99;
        assert(prepare(&s,&tok));
        for(unsigned i=0;i<8;++i)if(h&(1U<<i))changed(&s,i%2!=0);
        for(unsigned w=0;w<2;++w)assert(commit(&s,tok,w!=0)==(!h&&!w));
    }
    Idle s=
    {
        UINT32_MAX,false,false
    };
    uint32_t tok;
    assert(prepare(&s,&tok));
    changed(&s,false);
    assert(!commit(&s,tok,false));
    puts("512 sleep admission cases; exhaustion: PASS");
    return 0;
}
