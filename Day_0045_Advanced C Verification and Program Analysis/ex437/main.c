#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static unsigned sat_inc(unsigned x)
{
    return x == UINT_MAX ? x : x + 1U;
}
int main(void)
{
    unsigned calls = 0;
    CHECK(++calls == 1U);
    CHECK(sat_inc(0U) == 1U);
    CHECK(sat_inc(UINT_MAX) == UINT_MAX);
#ifdef INJECT_FAILURE
    CHECK(sat_inc(UINT_MAX) == 0U);
#endif
    puts("Always-on checks and single evaluation: PASS");
}
