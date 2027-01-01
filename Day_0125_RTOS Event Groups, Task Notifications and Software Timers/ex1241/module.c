#include "module.h"
#include <string.h>
bool arm(Timer *t,uint32_t now,uint32_t delay)
{
    if(!t||!delay||delay>INT32_MAX)return false;
    *t=(Timer)
    {
        now,delay,true
    };
    return true;
}
void cancel(Timer *t)
{
    if(t)t->armed=false;
}
bool poll(Timer *t,uint32_t now)
{
    if(!t||!t->armed||now-t->stamp<t->delay)return false;
    t->armed=false;
    return true;
}
