#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static int8_t sat(int8_t a,int8_t b)
{
    if (b > 0 && a > INT8_MAX - b) return INT8_MAX;
    if (b < 0 && a < INT8_MIN - b) return INT8_MIN;
    return (int8_t)(a + b);
}
static int8_t oracle(int8_t a,int8_t b)
{
    int16_t v = (int16_t)a + (int16_t)b;
    if (v > 127) v = 127;
    if (v < -128) v = -128;
    return (int8_t)v;
}
int main(void)
{
    unsigned long cases = 0;
    for (int a=-128; a<=127; ++a)
        for (int b=-128; b<=127; ++b) {
            CHECK(sat((int8_t)a,(int8_t)b)==oracle((int8_t)a,(int8_t)b));
            ++cases;
        }
    printf("%lu signed saturation pairs: PASS\n",cases);
}
