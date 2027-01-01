#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned b=0;b<64;++b) for(unsigned u=0;u<128;++u) {
        Quota q; reset(&q,b);
        bool ok=u>0 && u<=b;
        assert(reserve(&q,u)==ok && q.left==(ok?b-u:b));
    }
    puts("8192 quota reservations: PASS");
    return 0;
}
