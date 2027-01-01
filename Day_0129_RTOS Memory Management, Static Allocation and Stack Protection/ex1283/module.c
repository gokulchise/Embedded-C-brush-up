#include "module.h"
#include <string.h>
bool create(Registry *r,unsigned id)
{
    if(!r||!id)return false;
    unsigned free_id=4;
    for(unsigned i=0;i<4;++i)
    {
        if(r->ids[i]==id)return false;
        if(!r->ids[i]&&free_id==4)free_id=i;
    }
    if(free_id==4)return false;
    r->ids[free_id]=id;
    return true;
}
bool remove_task(Registry *r,unsigned id)
{
    if(!r||!id)return false;
    for(unsigned i=0;i<4;++i)
    {
        if(r->ids[i]==id)
        {
            r->ids[i]=0;
            return true;
        }
    }
    return false;
}
