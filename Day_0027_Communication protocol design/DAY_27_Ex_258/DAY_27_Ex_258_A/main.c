#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
#define EVENTS UINT32_C(7)
static void write_w1c(uint32_t *status,uint32_t value) { *status &= ~(value & EVENTS); }
static bool acknowledge(uint32_t *status,uint32_t flags)
{
    if (!status || (flags & ~EVENTS)) return false;
    write_w1c(status,flags); return true;
}
int main(void)
{
    uint32_t status=0xA7U;
    CHECK(acknowledge(&status,2U)); CHECK(status==0xA5U);
    CHECK(acknowledge(&status,0U)); CHECK(status==0xA5U);
    CHECK(!acknowledge(&status,8U)); CHECK(status==0xA5U);
    printf("Status=0x%02" PRIX32 "; unrelated flags preserved: PASS\n",status);
}
