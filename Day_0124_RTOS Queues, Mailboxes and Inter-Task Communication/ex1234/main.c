#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    Buffer b=
    {
        0
    };
    for(uint32_t i=1;i<=1000;++i)
    {
        uint32_t t=0;
        uint16_t out=999;
        assert(acquire(&b,&t)&&t==i);
        assert(!acquire(&b,&t));
        assert(!publish(&b,t-1,5));
        assert(!receive(&b,t,&out)&&out==999);
        assert(publish(&b,t,(uint16_t)i));
        assert(!publish(&b,t,0));
        assert(!receive(&b,t-1,&out)&&out==999);
        assert(receive(&b,t,&out)&&out==i);
        assert(!release(&b,t-1));
        assert(release(&b,t));
        assert(!release(&b,t));
    }
    b.gen=UINT32_MAX;
    uint32_t t=0;
    assert(!acquire(&b,&t)&&!t);
    puts("1000 ownership cycles; stale token and exhaustion: PASS");
    return 0;
}
