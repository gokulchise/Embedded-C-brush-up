#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
static void set_alias(uint32_t *reg,uint32_t mask) { *reg |= mask; }
static void clear_alias(uint32_t *reg,uint32_t mask) { *reg &= ~mask; }
int main(void)
{
    uint32_t reg=0; uint32_t snapshot=reg;
    set_alias(&reg,2U); /* Another context sets bit 1. */
    reg=snapshot|1U; CHECK(reg==1U); puts("Stale RMW lost bit 1");
    reg=0; set_alias(&reg,2U); set_alias(&reg,1U); CHECK(reg==3U);
    clear_alias(&reg,1U); CHECK(reg==2U);
    puts("Alias set/clear preserved unrelated update: PASS");
}
