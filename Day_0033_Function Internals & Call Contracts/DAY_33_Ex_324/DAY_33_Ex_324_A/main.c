#include "check.h"
#include <stdbool.h>
typedef struct Dispatcher Dispatcher;
typedef void (*Fn)(Dispatcher *,void *);
struct Dispatcher {Fn fn;void *ctx;bool busy;};
static bool dispatch(Dispatcher *d)
{
    if(!d||!d->fn||d->busy)return false;
    d->busy=true;d->fn(d,d->ctx);d->busy=false;return true;
}
typedef struct {Dispatcher *other;unsigned calls,rejected;} Context;
static void nested(Dispatcher *d,void *ctx)
{
    Context *c=ctx;++c->calls;
    if(!dispatch(d))++c->rejected;
    CHECK(dispatch(c->other));
}
static void leaf(Dispatcher *d,void *ctx){(void)d;unsigned *count=ctx;++*count;}
int main(void)
{
    unsigned count=0;Dispatcher b={leaf,&count,false};
    Context c={&b,0,0};Dispatcher a={nested,&c,false};
    CHECK(dispatch(&a));CHECK(c.calls==1&&c.rejected==1&&count==1);
    CHECK(!a.busy&&!b.busy);CHECK(dispatch(&a));CHECK(count==2&&c.rejected==2);
    CHECK(!dispatch(NULL));
    printf("Nested calls=%u; same-instance rejections=%u\n",count,c.rejected);
    puts("Reentrancy policy: PASS");return 0;
}
