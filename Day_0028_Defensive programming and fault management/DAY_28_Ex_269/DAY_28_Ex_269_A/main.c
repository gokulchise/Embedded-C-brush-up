#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct { bool selected; unsigned shifts, assert_count, release_count, fail_at; } Spi;
static bool transaction(Spi *s,const uint8_t *data,size_t n)
{
    if(!s || !data || !n || s->selected) return false;
    s->selected=true; ++s->assert_count; bool ok=true;
    for(size_t i=0;i<n;i++) { CHECK(s->selected); ++s->shifts;
        if(s->fail_at==s->shifts) { ok=false; break; }
        (void)data[i]; }
    s->selected=false; ++s->release_count; return ok;
}
int main(void)
{
    uint8_t data[]={0xA0,0x12,0x34};
    for(unsigned f=0;f<=3;f++) { Spi s={.fail_at=f}; CHECK(transaction(&s,data,3)==(f==0));
        CHECK(!s.selected && s.assert_count==1 && s.release_count==1);
        CHECK(s.shifts==(f?f:3)); }
    Spi busy={.selected=true}; CHECK(!transaction(&busy,data,3)); CHECK(busy.selected);
    puts("CS cleanup on success and each byte failure: PASS");
}
