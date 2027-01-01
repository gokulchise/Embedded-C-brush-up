#include "module.h"
#include <string.h>
bool post(Queue *q,Command c)
{
    if(!q||q->n>=4||c.id>=3||(c.start&&(!c.delay||c.delay>INT32_MAX)))return false;
    q->data[(q->head+q->n)%4U]=c;
    ++q->n;
    return true;
}
bool take(Queue *q,Command *out)
{
    if(!q||!out||!q->n)return false;
    *out=q->data[q->head];
    q->head=(q->head+1U)%4U;
    --q->n;
    return true;
}
