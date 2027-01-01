#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
int main(void)
{
    unsigned cases=0;
    for(size_t c=0;c<16;++c)for(size_t s=0;s<16;++s)for(size_t h=0;h<8;++h)for(size_t cap=0;cap<32;++cap)
    {
        size_t v=999;
        bool ok=c&&s&&c*s+h<=cap;
        assert(layout(c,s,h,cap,&v)==ok);
        assert(v==(ok?c*s+h:999));
        ++cases;
    }
    size_t v=99;
    assert(!layout(SIZE_MAX,2,0,SIZE_MAX,&v)&&v==99);
    printf("%u layout cases: PASS\n",cases);
    return 0;
}
