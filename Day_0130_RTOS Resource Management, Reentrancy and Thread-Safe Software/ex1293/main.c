#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
static int worker(void *ctx)
{
    unsigned id=*(unsigned *)ctx;
    assert(get_status()==0);
    for(unsigned i=0;i<10000;++i)
    {
        set_status(id);
        thrd_yield();
        assert(get_status()==id);
    }
    return 0;
}
int main(void)
{
    set_status(99);
    unsigned ids[4]=
    {
        1,2,3,4
    };
    thrd_t t[4];
    for(unsigned i=0;i<4;++i)assert(thrd_create(&t[i],worker,&ids[i])==thrd_success);
    for(unsigned i=0;i<4;++i)
    {
        int r;
        assert(thrd_join(t[i],&r)==thrd_success&&r==0);
    }
    assert(get_status()==99);
    puts("40000 thread-local status checks: PASS");
    return 0;
}
