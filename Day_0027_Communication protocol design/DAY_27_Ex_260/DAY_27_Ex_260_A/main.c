#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct { uint32_t pending; unsigned reads; } Device;
static uint32_t read_status(Device *d) { uint32_t s=d->pending; d->pending=0; ++d->reads; return s; }
static unsigned dispatch(Device *d)
{
    uint32_t s=read_status(d); unsigned count=0;
    if (s & 1U) { puts("RX handled"); ++count; }
    if (s & 2U) { puts("FAULT handled"); ++count; }
    return count;
}
int main(void)
{
    Device d={3U,0U}; CHECK(dispatch(&d)==2U); CHECK(d.reads==1U);
    CHECK(dispatch(&d)==0U); CHECK(d.reads==2U);
    puts("Single-snapshot dispatch: PASS");
}
