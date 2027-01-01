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
    uint8_t count;
    uint32_t lost;
}
Counter;
static void post(Counter *c)
{
    if(c->count<UINT8_MAX)++c->count;
    else if(c->lost<UINT32_MAX)++c->lost;
}
int main(void)
{
    Counter c=
    {
        0
    };
    for(unsigned i=0;i<260;i++)post(&c);
    CHECK(c.count==255&&c.lost==5);
    c.lost=UINT32_MAX;
    post(&c);
    CHECK(c.lost==UINT32_MAX);
    printf("Count=%u lost=5 before saturation: PASS\n", (unsigned)c.count);
}
