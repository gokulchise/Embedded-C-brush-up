/* Exercise 296: Capstone: Integrated temperature monitoring node */
#include "monitor.h"
#include <assert.h>
#include <stdio.h>
typedef struct {uint8_t bytes[FRAME_SIZE];size_t n,limit;} Sink;
static size_t send_bytes(void *ctx,const uint8_t *p,size_t n){Sink *s=ctx;if(n>s->limit)n=s->limit;if(n>sizeof s->bytes-s->n)n=sizeof s->bytes-s->n;memcpy(s->bytes+s->n,p,n);s->n+=n;return n;}
int main(void)
{
    Node n;
    Node_Init(&n);
    assert(!Node_Config(&n,(Config){0,200,800}));
    Node_Poll(&n,0);
    assert(!n.relay);
    assert(Node_Due(&n));
    assert(Node_Sample(&n,2048));
    Node_Command(&n,CMD_RESET);
    Node_Command(&n,decode("START",5));
    assert(n.relay);
    Sink s={.limit=2};
    while(n.mail.busy)(void)flush(&n.mail,send_bytes,&s);
    assert(frame_valid(s.bytes,s.n));
    Node_Poll(&n,99);
    assert(!Node_Due(&n));
    Node_Poll(&n,100);
    assert(Node_Due(&n));
    assert(Node_Sample(&n,4095));
    assert(!n.relay && n.control.latched);
    Node_Poll(&n,200);
    assert(Node_Sample(&n,2048));
    Node_Command(&n,CMD_START);
    assert(!n.relay);
    Node_Command(&n,CMD_RESET);
    assert(!n.relay);
    Node_Command(&n,CMD_START);
    assert(n.relay);
    Node_Poll(&n,450);
    assert(!n.relay);
    n.events.pending=5;
    Node_Poll(&n,451);
    assert(n.events.pending==3 && n.handled==2);
    puts("Normal -> overtemp -> reset/start -> stale; telemetry and event budget: PASS");
    
    return 0;
}
