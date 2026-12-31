#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef enum { CPU_OWNED,DMA_ACTIVE,CANCEL_PENDING } Owner;
typedef struct { Owner owner; uint8_t buf[4]; } Dma;
static bool start(Dma *d) { if(d->owner!=CPU_OWNED) return false; d->owner=DMA_ACTIVE; return true; }
static bool cancel(Dma *d) { if(d->owner!=DMA_ACTIVE) return false; d->owner=CANCEL_PENDING; return true; }
static bool acknowledge(Dma *d) { if(d->owner!=CANCEL_PENDING) return false; d->owner=CPU_OWNED; return true; }
static bool complete(Dma *d) { if(d->owner!=DMA_ACTIVE) return false; d->owner=CPU_OWNED; return true; }
static bool cpu_write(Dma *d,uint8_t v) { if(d->owner!=CPU_OWNED) return false; d->buf[0]=v; return true; }
int main(void)
{
    Dma d={0}; CHECK(cpu_write(&d,10)); CHECK(start(&d)); CHECK(!start(&d)); CHECK(!cpu_write(&d,20));
    CHECK(cancel(&d)); CHECK(!cpu_write(&d,30)); CHECK(!complete(&d)); CHECK(acknowledge(&d));
    CHECK(cpu_write(&d,40)); CHECK(start(&d)); CHECK(complete(&d)); CHECK(!acknowledge(&d)); CHECK(cpu_write(&d,50));
    printf("Final buffer byte=%u; ownership and cancellation: PASS\n",(unsigned)d.buf[0]);
}
