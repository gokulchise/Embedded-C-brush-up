#include "module.h"
#include <string.h>

bool vote(Watchdog *w,unsigned id,uint32_t epoch)
{
    if(!w||w->failed||id>=3||epoch!=w->epoch) return false;
    w->votes|=1U<<id; return true;
}
Result service(Watchdog *w,uint32_t now,bool critical,Feed feed,void *ctx)
{
    if(w->failed||critical){w->failed=true;return INHIBITED;}
    uint32_t elapsed=now-w->stamp;
    if(elapsed>=8U){w->failed=true;return EXPIRED;}
    if(elapsed<3U||w->votes!=7U)return WAIT;
    if(w->epoch==UINT32_MAX){w->failed=true;return EXHAUSTED;}
    if(!feed||!feed(ctx)){w->failed=true;return IO_ERROR;}
    w->stamp=now; ++w->epoch; w->votes=0; return FED;
}
