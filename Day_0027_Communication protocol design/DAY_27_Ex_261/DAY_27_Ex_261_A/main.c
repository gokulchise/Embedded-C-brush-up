#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct { uint8_t shadow, hardware; bool fail, known; } Device;
static bool write_hw(Device *d,uint8_t v)
{
    if (d->fail) return false; /* Model: definite no-write failure. */
    d->hardware=v; return true;
}
static bool update(Device *d,uint8_t mask,uint8_t val)
{
    if (!d || !d->known || (val & (uint8_t)~mask)) return false;
    uint8_t next=(uint8_t)((d->shadow & (uint8_t)~mask)|val);
    if (!write_hw(d,next)) return false;
    d->shadow=next; return true;
}
int main(void)
{
    Device d={0xA0U,0xA0U,false,true};
    CHECK(update(&d,3U,2U)); CHECK(d.shadow==0xA2U && d.hardware==0xA2U);
    d.fail=true; CHECK(!update(&d,3U,1U)); CHECK(d.shadow==0xA2U);
    d.fail=false; d.known=false; CHECK(!update(&d,3U,1U));
    printf("Shadow=0x%02X; failed writes preserve shadow: PASS\n",(unsigned)d.shadow);
}
