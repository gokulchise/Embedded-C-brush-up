#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct { uint32_t counter; bool advance_always; bool advance_once; } Clock;
static uint16_t read_hi(const Clock *c) { return (uint16_t)(c->counter>>16U); }
static uint16_t read_lo(Clock *c)
{
    uint16_t low=(uint16_t)c->counter;
    if(c->advance_always || c->advance_once) { c->counter+=UINT32_C(65536); c->advance_once=false; }
    return low;
}
static bool read_coherent(Clock *c,unsigned tries,uint32_t *out)
{
    if (!c || !out) return false;
    while(tries--) { uint16_t h=read_hi(c),l=read_lo(c),h2=read_hi(c);
        if(h==h2) { *out=((uint32_t)h<<16U)|l; return true; } }
    return false;
}
int main(void)
{
    Clock c={0x1234FFFFU,false,true}; uint32_t out=0;
    CHECK(read_coherent(&c,2U,&out)); CHECK(out==0x1235FFFFU);
    c.advance_always=true; CHECK(!read_coherent(&c,3U,&out)); CHECK(out==0x1235FFFFU);
    CHECK(!read_coherent(&c,0U,&out));
    printf("Coherent=0x%08" PRIX32 "; bounded retry: PASS\n",out);
}
