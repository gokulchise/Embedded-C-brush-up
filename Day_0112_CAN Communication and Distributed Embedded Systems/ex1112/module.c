#include "module.h"
#include <string.h>
bool valid(Frame f)
{
    return f.id<=0x7FF && f.len<=8;
}
bool post(Queue *q,Frame f)
{
    if(!q||q->n>=4||!valid(f))return false;
    q->a[q->n++]=f;
    return true;
}
bool pop(Queue *q,Frame *out)
{
    if(!q||!out||!q->n)return false;
    size_t b=0;
    for(size_t i=1;i<q->n;i++)if(q->a[i].id<q->a[b].id)b=i;
    *out=q->a[b];
    --q->n;
    memmove(q->a+b,q->a+b+1,(q->n-b)*sizeof(Frame));
    return true;
}
