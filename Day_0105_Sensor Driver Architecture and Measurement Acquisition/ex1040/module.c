#include "module.h"
#include <string.h>

Status acquire(Cache *c,bool ready,Read f,void *ctx){
    if(!c || !f) return ERROR;
    if(!ready) return IDLE;
    uint16_t v=0;
    if(!f(ctx,&v)||v>4095) return ERROR;
    *c=(Cache){v,true}; return OK;
}
