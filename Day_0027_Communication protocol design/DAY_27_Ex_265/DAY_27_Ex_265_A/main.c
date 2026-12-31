#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct { bool clock, configured, enabled; unsigned trace[6],n; } Device;
static bool init(Device *d,unsigned fail)
{
    if(!d || d->clock || d->configured || d->enabled) return false;
    d->n=0;
    if(fail==1U) return false;
    d->clock=true; d->trace[d->n++]=1;
    if(fail==2U) goto rollback_clock;
    d->configured=true; d->trace[d->n++]=2;
    if(fail==3U) goto rollback_config;
    d->enabled=true; d->trace[d->n++]=3; return true;
rollback_config:
    d->configured=false; d->trace[d->n++]=4;
rollback_clock:
    d->clock=false; d->trace[d->n++]=5; return false;
}
int main(void)
{
    for(unsigned f=0;f<=3;f++) { Device d={0}; bool ok=init(&d,f);
        CHECK(ok==(f==0)); CHECK(d.clock==ok && d.configured==ok && d.enabled==ok);
        if(f==3) { CHECK(d.n==4 && d.trace[0]==1 && d.trace[1]==2 && d.trace[2]==4 && d.trace[3]==5); }
        printf("Failure stage %u: %s\n",f,ok?"READY":"ROLLED BACK"); }
    puts("Ordered init and rollback: PASS");
}
