#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    Tx t={0}; uint32_t a=0,b=0;
    for (unsigned i=0;i<1000;++i) {
        assert(begin(&t,&a)); cancel(&t); assert(begin(&t,&b));
        assert(!finish(&t,a,10)); assert(!finish(&t,b,4096));
        assert(finish(&t,b,100)); assert(t.valid && t.value==100); assert(!finish(&t,b,1));
    }
    t.token=UINT32_MAX; assert(!begin(&t,&a));
    puts("1000 stale-token scenarios; exhaustion: PASS");
    return 0;
}
