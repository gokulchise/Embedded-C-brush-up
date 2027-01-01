#include "module.h"
#include <string.h>
#include <limits.h>

Status command(Cache *c,uint8_t seq,uint8_t arg,Apply f,void *ctx,uint16_t *out)
{
    if(!c||!f||!out)return FAILURE;
    if(c->valid&&c->seq==seq){if(c->arg!=arg)return CONFLICT;*out=c->response;return REPLAY;}
    uint16_t r=0;
    if(!f(ctx,arg,&r))return FAILURE;
    *c=(Cache){true,seq,arg,r};*out=r;return NEW;
}
