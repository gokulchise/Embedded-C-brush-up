#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct
{
    unsigned left,used,calls;
}
Mock;
static bool read_mock(void *ctx,uint8_t *v)
{
    Mock *m=ctx;
    ++m->calls;
    if(!m->left)return false;
    --m->left;
    *v=(uint8_t)m->used;
    return true;
}
static void consume_mock(void *ctx,uint8_t v)
{
    Mock *m=ctx;
    assert(v==m->used);
    ++m->used;
}
int main(void)
{
    for(unsigned n=0;n<32;++n)for(unsigned b=0;b<32;++b)
    {
        Mock m=
        {
            .left=n
        };
        unsigned r=n<b?n:b;
        assert(drain(b,read_mock,consume_mock,&m)==r);
        assert(m.used==r&&m.left==n-r&&m.calls==r+(n<b?1U:0U));
    }
    puts("1024 deferred drain configurations: PASS");
    return 0;
}
