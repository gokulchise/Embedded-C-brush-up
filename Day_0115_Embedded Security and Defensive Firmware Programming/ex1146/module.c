#include "module.h"
#include <string.h>

Result apply(Config *s,const uint8_t *a,size_t n,const uint8_t *tag,size_t m,Verify verify,Commit commit,void *ctx)
{
    if(!s || !a || n!=7 || !tag || m!=16 || !verify || !commit || a[0]!=1 || a[1]!=2 || a[6]>100)
        return INVALID;
    if(!verify(ctx,a,n,tag,m)) return AUTH_FAIL;
    uint32_t seq=0;
    for(size_t i=2;i<6;++i) seq=(seq<<8)|a[i];
    if(seq<=s->seq) return REPLAY;
    Config next={seq,a[6]};
    if(!commit(ctx,next)) return STORE_FAIL;
    *s=next;
    return APPLIED;
}
