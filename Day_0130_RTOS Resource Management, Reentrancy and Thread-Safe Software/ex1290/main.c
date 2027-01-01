#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
static int worker(void *ctx)
{
    mtx_t *m=ctx;
    for(unsigned i=0;i<1000;++i)assert(try_acquire(m)==BUSY);
    return 0;
}
int main(void)
{
    mtx_t m;
    assert(mtx_init(&m,mtx_plain)==thrd_success);
    assert(mtx_lock(&m)==thrd_success);
    thrd_t t;
    assert(thrd_create(&t,worker,&m)==thrd_success);
    int r;
    assert(thrd_join(t,&r)==thrd_success&&r==0);
    assert(mtx_unlock(&m)==thrd_success);
    assert(try_acquire(&m)==ACQUIRED);
    assert(mtx_unlock(&m)==thrd_success);
    mtx_destroy(&m);
    puts("1000 contended try-locks; available lock: PASS");
    return 0;
}
