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
    for(unsigned i=0;i<4;i++)assert(thrd_join(t[i],NULL)==thrd_success);
    assert(atomic_load(&c.count)==255);
    puts("4000 attempted increments; saturated at 255: PASS");
}
