/* Exercise 293: Backpressure-aware transmit mailbox */
#include "node.h"
#include <assert.h>
#include <stdio.h>
typedef struct {uint8_t bytes[FRAME_SIZE];size_t n,limit;} Sink;
static size_t send_bytes(void *ctx,const uint8_t *p,size_t n){Sink *s=ctx;if(n>s->limit)n=s->limit;if(n>sizeof s->bytes-s->n)n=sizeof s->bytes-s->n;memcpy(s->bytes+s->n,p,n);s->n+=n;return n;}
int main(void)
{
    Mail m={0};
    uint8_t p[FRAME_SIZE];
    assert(encode(365,false,p,sizeof p));
    assert(offer(&m,p));
    assert(!offer(&m,p));
    Sink s={.limit=0};
    assert(!flush(&m,send_bytes,&s)&&m.sent==0);
    s.limit=2;
    assert(!flush(&m,send_bytes,&s));
    assert(!flush(&m,send_bytes,&s));
    assert(flush(&m,send_bytes,&s));
    assert(s.n==FRAME_SIZE && memcmp(s.bytes,p,FRAME_SIZE)==0);
    puts("Zero progress, partial writes, busy rejection: PASS");
    
    return 0;
}
