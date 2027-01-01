#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
static bool valid(uint32_t a, uint32_t b, uint32_t n, unsigned w)
{
    return (w==1||w==2||w==4)&&n&&a%w==0&&b%w==0&&n%w==0;
}
int main(void)
{
    CHECK(valid(0x1000, 0x2000, 8, 4));
    CHECK(!valid(0x1001, 0x2000, 8, 4));
    CHECK(!valid(0x1000, 0x2002, 8, 4));
    CHECK(!valid(0x1000, 0x2000, 7, 4));
    CHECK(!valid(0, 0, 8, 3));
    puts("Widths 1/2/4; misalignment and partial word rejected: PASS");
}
