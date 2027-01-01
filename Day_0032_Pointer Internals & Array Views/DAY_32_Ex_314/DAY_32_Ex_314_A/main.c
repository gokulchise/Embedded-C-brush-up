#include "check.h"
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
typedef struct {int32_t last;uint32_t count;} Stats;
typedef void (*Callback)(Stats *,int32_t);
typedef struct {Callback fn;Stats *ctx;bool dispatching;} Registry;
static bool register_cb(Registry *r,Callback fn,Stats *ctx)
{
    if(!r || !fn || !ctx || r->fn || r->dispatching) return false;
    r->fn=fn;r->ctx=ctx;return true;
}
static bool unregister_cb(Registry *r)
{
    if(!r || !r->fn || r->dispatching) return false;
    r->fn=NULL;r->ctx=NULL;return true;
}
static bool publish(Registry *r,int32_t v)
{
    if(!r || !r->fn || r->dispatching) return false;
    r->dispatching=true;r->fn(r->ctx,v);r->dispatching=false;return true;
}
static void update(Stats *s,int32_t v){s->last=v;if(s->count<UINT32_MAX) ++s->count;}
int main(void)
{
    Registry r={0};
    {Stats s={0};CHECK(!register_cb(&r,update,NULL));CHECK(register_cb(&r,update,&s));
     CHECK(!register_cb(&r,update,&s));CHECK(publish(&r,365));CHECK(publish(&r,400));
     CHECK(s.last==400&&s.count==2);printf("Last=%" PRId32 " Count=%" PRIu32 "\n",s.last,s.count);
     CHECK(unregister_cb(&r));}
    CHECK(!publish(&r,500));CHECK(r.ctx==NULL);
    puts("Typed callback lifetime: PASS");return 0;
}
