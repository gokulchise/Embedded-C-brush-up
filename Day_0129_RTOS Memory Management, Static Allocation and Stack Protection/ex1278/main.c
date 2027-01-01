#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
int main(void)
{
    unsigned cases=0;
    for(size_t o=0;o<=128;++o)for(size_t n=0;n<=128;++n)
    {
        bool ref=o>=16&&o+n<=128&&n>=64&&o%8==0&&n%8==0;
        assert(stack_ok(o,n,128,16)==ref);
        ++cases;
    }
    assert(!stack_ok(SIZE_MAX,64,128,16));
    printf("%u stack extents: PASS\n",cases);
    return 0;
}
