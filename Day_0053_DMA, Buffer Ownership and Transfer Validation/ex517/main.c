#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
static bool valid(uint32_t a, uint32_t n)
{
    return n!=0&&a>=0x20000000U&&a<0x20001000U&&n<=0x20001000U-a;
}
int main(void)
{
    CHECK(valid(0x20000000, 4096));
    CHECK(valid(0x20000fff, 1));
    CHECK(!valid(0x20000fff, 2));
    CHECK(!valid(0x1fffffff, 2));
    CHECK(!valid(0xffffffff, 2));
    CHECK(!valid(0x20000000, 0));
    puts("DMA window and overflow boundaries: PASS");
}
