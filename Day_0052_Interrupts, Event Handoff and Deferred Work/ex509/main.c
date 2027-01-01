#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
int main(void)
{
    atomic_uint e;
    atomic_init(&e, 1U);
    unsigned a=atomic_load(&e);
    atomic_fetch_or(&e, 2U);
    atomic_store(&e, 0U);
    CHECK(a==1&&atomic_load(&e)==0);
    atomic_store(&e, 1U);
    a=atomic_exchange(&e, 0U);
    atomic_fetch_or(&e, 2U);
    CHECK(a==1&&atomic_exchange(&e, 0U)==2);
    puts("Lost-event interleaving reproduced; atomic exchange preserves later post: PASS");
}
