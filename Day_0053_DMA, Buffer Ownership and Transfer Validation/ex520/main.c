#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef enum
{
    RX, TX
}
Dir;
typedef struct
{
    Dir dir;
    uint32_t src, dst, count, width;
    bool mem_inc;
}
Desc;
static bool valid(Desc d)
{
    if((d.dir!=RX&&d.dir!=TX)||!d.mem_inc||!d.count||(d.width!=1&&d.width!=2&&d.width!=4)||d.count>4096U/d.width)return false;
    uint32_t p=d.dir==RX?d.src:d.dst, m=d.dir==RX?d.dst:d.src, n=d.count*d.width;
    return p==0x40004404U&&m>=0x20000000U&&m<0x20001000U&&m%d.width==0&&p%d.width==0&&n<=0x20001000U-m;
}
int main(void)
{
    Desc d=
    {
        RX, 0x40004404, 0x20000000, 8, 1, true
    };
    CHECK(valid(d));
    d.dir=TX;
    CHECK(!valid(d));
    uint32_t a=d.src;
    d.src=d.dst;
    d.dst=a;
    CHECK(valid(d));
    d.count=4097;
    CHECK(!valid(d));
    puts("RX/TX direction, fixed endpoint and count: PASS");
}
