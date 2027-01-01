#include "module.h"
#include <string.h>
#include <limits.h>

bool feed(Parser *p,uint8_t b,uint32_t now,size_t *len)
{
    if(p->state!=SYNC&&now-p->stamp>=5U){p->state=SYNC;p->n=0;}
    p->stamp=now;
    if(p->state==SYNC){if(b==0xA5)p->state=LENGTH;return false;}
    if(p->state==LENGTH){if(!b||b>8){p->state=b==0xA5?LENGTH:SYNC;return false;}p->want=b;p->n=0;p->state=PAYLOAD;return false;}
    p->a[p->n++]=b;
    if(p->n==p->want){*len=p->n;p->state=SYNC;return true;}
    return false;
}
