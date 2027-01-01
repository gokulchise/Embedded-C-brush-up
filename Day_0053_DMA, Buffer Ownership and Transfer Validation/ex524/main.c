#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef struct
{
    uint32_t gen;
    bool active;
}
Dma;
static bool start(Dma *d, uint32_t *token)
{
    if(d->active||d->gen==UINT32_MAX)return false;
    d->active=true;
    *token=++d->gen;
    return true;
}
static bool complete(Dma *d, uint32_t token)
{
    if(!d->active||token!=d->gen)return false;
    d->active=false;
    return true;
}
int main(void)
{
    Dma d=
    {
        0
    };
    uint32_t a, b;
    CHECK(start(&d, &a)&&complete(&d, a));
    CHECK(start(&d, &b)&&!complete(&d, a));
    CHECK(complete(&d, b)&&!complete(&d, b));
    d.gen=UINT32_MAX;
    CHECK(!start(&d, &a));
    puts("Stale/duplicate completion and generation exhaustion: PASS");
}
