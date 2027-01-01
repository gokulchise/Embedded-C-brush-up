#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { bool ok; unsigned calls; } Mock;
static bool mock_feed(void *ctx) { Mock *m=ctx; ++m->calls; return m->ok; }

int main(void)
{
    /* Use a callback defined below by the generator. */
    for(unsigned mask=0;mask<8;++mask)
        for(uint32_t dt=0;dt<12;++dt)
            for(unsigned critical=0;critical<2;++critical)
                for(unsigned backend=0;backend<2;++backend)
                {
                    Watchdog w={UINT32_MAX-2U,10,0,false};
                    Mock m={backend!=0,0};
                    for(unsigned i=0;i<3;++i) if(mask&(1U<<i)) assert(vote(&w,i,10));
                    assert(!vote(&w,0,9)); assert(!vote(&w,3,10));
                    Result expected=critical?INHIBITED:dt>=8?EXPIRED:dt<3||mask!=7?WAIT:backend?FED:IO_ERROR;
                    assert(service(&w,UINT32_MAX-2U+dt,critical!=0,mock_feed,&m)==expected);
                    assert(m.calls==(expected==FED||expected==IO_ERROR?1U:0U));
                    assert(w.epoch==(expected==FED?11U:10U));
                    assert(w.votes==(expected==FED?0U:mask));
                    assert(w.failed==(expected==INHIBITED||expected==EXPIRED||expected==IO_ERROR));
                    if(w.failed) assert(service(&w,0,false,mock_feed,&m)==INHIBITED);
                    if(expected==FED) assert(!vote(&w,0,10));
                }
    Watchdog w={0,UINT32_MAX,7,false}; Mock m={true,0};
    assert(service(&w,3,false,mock_feed,&m)==EXHAUSTED && !m.calls);
    puts("384 watchdog configurations; stale votes and epoch exhaustion: PASS");
    return 0;
}
