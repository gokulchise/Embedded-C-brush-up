#include "module.h"
#include <string.h>
bool read(Queue *q,uint16_t *out,unsigned count,bool consume)
{
    if(!q||!out||!count||count>q->n)return false;
    for(unsigned i=0;i<count;++i)out[i]=q->data[(q->head+i)%4];
    if(consume)
    {
        q->head=(q->head+count)%4;
        q->n-=count;
    }
    return true;
}
