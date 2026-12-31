#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
#define WRITABLE UINT32_C(0x0F)
static bool update(uint32_t *reg, uint32_t mask, uint32_t value)
{
    if (!reg || (mask & ~WRITABLE) || (value & ~mask)) return false;
    *reg = (*reg & ~mask) | value;
    return true;
}
int main(void)
{
    uint32_t reg=0xA5A50003U;
    CHECK(update(&reg,0x0CU,0x08U)); CHECK(reg==0xA5A5000BU);
    CHECK(!update(&reg,0x10U,0x10U)); CHECK(!update(&reg,3U,4U));
    CHECK(!update(NULL,1U,1U)); CHECK(reg==0xA5A5000BU);
    printf("Register=0x%08" PRIX32 "\nPermissions and reserved bits: PASS\n",reg);
}
