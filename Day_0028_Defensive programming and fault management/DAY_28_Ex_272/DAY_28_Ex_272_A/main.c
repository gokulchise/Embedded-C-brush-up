#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef enum { START,ADDR_W,REG,RESTART,ADDR_R,READ_ACK,READ_NACK,STOP } Step;
typedef struct { Step trace[8]; size_t n; unsigned fail_at; bool active; } Bus;
static bool step(Bus *b,Step s) { b->trace[b->n++]=s; return b->n!=b->fail_at; }
static bool read_reg(Bus *b,uint16_t *out)
{
    if(!b || !out || b->active) return false;
    b->n=0; b->active=true; /* Acquired bus, even if START reports a failure. */
    const Step steps[]={START,ADDR_W,REG,RESTART,ADDR_R,READ_ACK,READ_NACK};
    bool ok=true;
    for(size_t i=0;i<sizeof steps/sizeof steps[0];i++) if(!step(b,steps[i])) { ok=false; break; }
    bool stopped=step(b,STOP); b->active=false; /* Model: stop always releases, may report failure. */
    if(!ok || !stopped) return false;
    *out=0x1234; return true;
}
int main(void)
{
    for(unsigned f=0;f<=8;f++) { Bus b={.fail_at=f}; uint16_t out=0xBEEF;
        CHECK(read_reg(&b,&out)==(f==0)); CHECK(!b.active && b.trace[b.n-1]==STOP);
        CHECK(out==(f?0xBEEF:0x1234)); if(!f) CHECK(b.n==8 && b.trace[3]==RESTART && b.trace[6]==READ_NACK); }
    puts("START -> write register -> repeated START -> read -> STOP");
    puts("All 8 failure positions and output preservation: PASS");
}
