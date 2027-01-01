#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
static int config_worker(void *ctx)
{
    Service *s=ctx;
    for(uint32_t i=0;i<10000;++i)
    {
        assert(configure(s,i,(uint16_t)(i%1000+1)));
        assert(!configure(s,i,500));
    }
    return 0;
}
static int sample_worker(void *ctx)
{
    Service *s=ctx;
    for(unsigned i=0;i<20000;++i)assert(publish(s,(uint16_t)(i%4096)));
    return 0;
}
static int reader(void *ctx)
{
    Service *s=ctx;
    uint32_t last=0;
    for(unsigned i=0;i<30000;++i)
    {
        Reading r;
        assert(snapshot(s,&r));
        assert(r.revision>=last&&r.gain>=1&&r.gain<=1000);
        if(r.valid)assert(r.raw<=4095&&r.mv==((uint32_t)r.raw*r.gain+500U)/1000U);
        last=r.revision;
    }
    return 0;
}
int main(void)
{
    Service s;
    assert(init(&s));
    thrd_t t[3];
    assert(thrd_create(&t[0],config_worker,&s)==thrd_success);
    assert(thrd_create(&t[1],sample_worker,&s)==thrd_success);
    assert(thrd_create(&t[2],reader,&s)==thrd_success);
    for(unsigned i=0;i<3;++i)
    {
        int r;
        assert(thrd_join(t[i],&r)==thrd_success&&r==0);
    }
    Reading v;
    assert(snapshot(&s,&v)&&v.revision==10000);
    assert(!configure(&s,9999,1000));
    assert(configure(&s,10000,800));
    assert(snapshot(&s,&v)&&!v.valid&&v.revision==10001);
    assert(publish(&s,2048));
    assert(snapshot(&s,&v)&&v.valid&&v.mv==1638);
    assert(!publish(&s,4096));
    assert(snapshot(&s,&v)&&v.raw==2048);
    mtx_destroy(&s.lock);
    puts("10000 configuration updates; 20000 publications; 30000 concurrent snapshots: PASS");
    return 0;
}
