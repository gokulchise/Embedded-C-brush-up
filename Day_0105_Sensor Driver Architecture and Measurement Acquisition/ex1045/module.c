#include "module.h"
#include <string.h>

State step(Retry *r,Read f,void *ctx){
    if(r->state!=PENDING)return r->state;
    uint16_t v=0;++r->attempts;
    if(f&&f(ctx,&v)&&v<=4095){r->raw=v;r->state=DONE;}
    else if(r->attempts>=3)r->state=FAILED;
    return r->state;
}
