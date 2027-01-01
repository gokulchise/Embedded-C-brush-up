#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned a=0;a<16;++a)for(unsigned b=0;b<16;++b)for(unsigned m=0;m<16;++m)
    {
        Wake w=
        {
            a
        };
        assert(capture(&w,b));
        assert(take(&w,m)==((a|b)&m));
        assert(w.pending==((a|b)&~m));
    }
    puts("4096 wake capture cases: PASS");
    return 0;
}
