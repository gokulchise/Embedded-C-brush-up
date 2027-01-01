#include "module.h"
#include <string.h>
#include <limits.h>

Status execute(Bus b, const Segment *a, size_t n)
{
    if(!b.select||!b.transfer||!a||!n||n>4) return INVALID;
    for(size_t i=0;i<n;++i) if(!a[i].data||!a[i].n||a[i].n>16) return INVALID;
    if(!b.select(b.ctx,true)) return SELECT_FAIL;
    bool ok=true;
    for(size_t i=0;i<n;++i) if(!b.transfer(b.ctx,a[i].data,a[i].n)){ok=false;break;}
    bool clean=b.select(b.ctx,false);
    return clean?(ok?OK:IO_FAIL):(ok?CLEANUP_FAIL:IO_AND_CLEANUP);
}
