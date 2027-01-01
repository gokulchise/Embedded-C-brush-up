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
    uintptr_t start, end;
}
Range;
static bool plan(uintptr_t a, uintptr_t n, Range *out)
{
    if(!out||!n||n>UINTPTR_MAX-a)return false;
    uintptr_t end=a+n, rem=end%32U, add=rem?32U-rem:0U;
    if(add>UINTPTR_MAX-end)return false;
    *out=(Range)
    {
        a-a%32U, end+add
    };
    return true;
}
int main(void)
{
    Range r;
    CHECK(plan(0x1003, 40, &r));
    CHECK(r.start==0x1000&&r.end==0x1040);
    CHECK(!plan(UINTPTR_MAX-1, 1, &r));
    CHECK(!plan(0, 0, &r));
    CHECK(r.start==0x1000&&r.end==0x1040);
    puts("Range [0x1000,0x1040); overflow rollback: PASS");
}
