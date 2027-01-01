#include "module.h"
#include <string.h>
bool push(Queue *q,Message m)
{
    if(!q||q->n==4||m.priority>3)return false;
    unsigned i=q->n;
    while(i&&q->a[i-1].priority>m.priority)
    {
        q->a[i]=q->a[i-1];
        --i;
    }
    q->a[i]=m;
    ++q->n;
    return true;
}
bool pop(Queue *q,Message *out)
{
    if(!q||!out||!q->n)return false;
    *out=q->a[0];
    --q->n;
    for(unsigned i=0;i<q->n;++i)q->a[i]=q->a[i+1];
    return true;
}
