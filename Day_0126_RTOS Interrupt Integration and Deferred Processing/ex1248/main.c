#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
int main(void)
{
    Counter c;
    atomic_init(&c.count,0);
    for(unsigned i=0;i<1024;++i)
    {
        for(unsigned j=0;j<i;++j)post(&c);
        assert(take(&c)==i);
        assert(!take(&c));
    }
    atomic_store(&c.count,UINT_MAX-1U);
    post(&c);
    post(&c);
    assert(take(&c)==UINT_MAX);
    puts("1024 atomic counter batches; saturation: PASS");
    return 0;
}
