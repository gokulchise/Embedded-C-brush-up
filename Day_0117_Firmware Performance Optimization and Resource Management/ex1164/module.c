#include "module.h"
#include <string.h>

bool drain(Queue *q,unsigned budget,uint8_t *out,unsigned cap,unsigned *count)
{
    if(!q || !count || q->head>=8 || q->n>8) return false;
    unsigned n=q->n<budget?q->n:budget;
    if(n>cap || (n&&!out)) return false;
    for(unsigned i=0;i<n;++i) out[i]=q->data[(q->head+i)%8U];
    q->head=(q->head+n)%8U; q->n-=n; *count=n; return true;
}
