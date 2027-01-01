#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

typedef struct { uint8_t a[16]; size_t n, limit; int fault; } Mock;
static int write_mock(void *ctx, const uint8_t *a, size_t n)
{
    Mock *m = ctx;
    if (m->fault) return m->fault;
    if (n > m->limit) n = m->limit;
    memcpy(m->a + m->n, a, n); m->n += n; return (int)n;
}
int main(void)
{
    const uint8_t a[] = {1,2,3,4,5,6,7,8,9};
    for (size_t b=1;b<=9;++b) for(size_t k=1;k<=9;++k) {
        Tx t={a,sizeof a,0}; Mock m={.limit=k};
        while(tx_step(&t,b,write_mock,&m)==PENDING) {}
        assert(t.offset==sizeof a && m.n==sizeof a && !memcmp(a,m.a,sizeof a));
    }
    Tx t={a,sizeof a,0}; Mock m={.limit=0};
    assert(tx_step(&t,4,write_mock,&m)==PENDING && t.offset==0);
    m.fault=-1; assert(tx_step(&t,4,write_mock,&m)==ERROR && t.offset==0);
    m.fault=5; assert(tx_step(&t,4,write_mock,&m)==ERROR && t.offset==0);
    puts("81 partial-write configurations; stall and invalid progress: PASS");
}
