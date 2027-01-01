#include "module.h"
#include <string.h>
bool analyze(const Task task[3],unsigned response[3])
{
    if(!task||!response)return false;
    unsigned result[3];
    for(unsigned i=0;i<3;++i)
    {
        Task v=task[i];
        if(!v.c||v.c>v.d||v.d>v.t||v.t>1000||v.b>1000)return false;
    }
    for(unsigned i=0;i<3;++i)
    {
        unsigned r=task[i].c+task[i].b;
        for(;;)
        {
            if(r>task[i].d)return false;
            unsigned next=task[i].c+task[i].b;
            for(unsigned j=0;j<i;++j)
            {
                unsigned t=task[j].t;
                next+=(r/t+(r%t!=0))*task[j].c;
            }
            if(next==r)break;
            r=next;
        }
        result[i]=r;
    }
    memcpy(response,result,sizeof result);
    return true;
}
