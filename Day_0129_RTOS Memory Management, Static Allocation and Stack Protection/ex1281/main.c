#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
int main(void)
{
    Pool p=
    {
        0
    };
    Token old=
    {
        0
    };
    for(unsigned i=0;i<1000;++i)
    {
        Token t;
        assert(take(&p,&t));
        assert(t.id==0&&t.gen==i+1);
        assert(!release(&p,old));
        assert(release(&p,t));
        assert(!release(&p,t));
        old=t;
    }
    p.gen[0]=UINT32_MAX;
    Token t;
    assert(take(&p,&t)&&t.id==1);
    puts("1000 allocation cycles; stale token and retirement: PASS");
    return 0;
}
