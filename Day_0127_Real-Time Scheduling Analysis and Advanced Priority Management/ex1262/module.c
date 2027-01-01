#include "module.h"
#include <string.h>
void release(Job *j,uint32_t now)
{
    j->stamp=now;
    j->pending=true;
    j->reported=false;
}
void poll(Job *j,uint32_t now)
{
    if(j->pending&&!j->reported&&now-j->stamp>=5U)
    {
        j->reported=true;
        if(j->misses<UINT32_MAX)++j->misses;
    }
}
void finish(Job *j,uint32_t now)
{
    /* completion exactly at deadline is on time if not already reported */if(j->pending&&now-j->stamp>5U)poll(j,now);
    j->pending=false;
}
