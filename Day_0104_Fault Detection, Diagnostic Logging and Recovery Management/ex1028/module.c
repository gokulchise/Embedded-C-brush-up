#include "module.h"
#include <string.h>

bool sample(Qualifier *q,Level v)
{
    bool qualify=q->active?v==LOW:v==HIGH;
    if(!qualify)q->count=0;
    else if(++q->count==(q->active?2U:3U)){q->active=!q->active;q->count=0;}
    return q->active;
}
