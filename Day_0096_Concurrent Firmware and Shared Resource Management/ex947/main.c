#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    Counter c=
    {
        0
    };
    thrd_t t[4];
    for(unsigned i=0;i<4;i++)assert(thrd_create(&t[i],worker,&c)==thrd_success);
    for(unsigned i=0;i<4;i++)
    {
        int r;
        assert(thrd_join(t[i],&r)==thrd_success&&r==0);
    }
    assert(atomic_load(&c.count)==40000);
    puts("4 threads; 40000 atomic increments: PASS");
}
