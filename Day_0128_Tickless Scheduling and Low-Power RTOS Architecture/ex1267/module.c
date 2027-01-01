#include "module.h"
#include <string.h>
bool earliest(const Timer t[3],uint32_t now,uint32_t *out)
{
    if(!t||!out)return false;
    bool found=false;
    uint32_t best=UINT32_MAX;
    for(unsigned i=0;i<3;++i)
    {
        if(!t[i].armed)continue;
        if(!t[i].delay||t[i].delay>INT32_MAX)return false;
        uint32_t age=now-t[i].stamp,d=age>=t[i].delay?0:t[i].delay-age;
        if(d<best)best=d;
        found=true;
    }
    if(found)*out=best;
    return found;
}
