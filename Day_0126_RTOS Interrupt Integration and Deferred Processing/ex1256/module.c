#include "module.h"
#include <string.h>
bool isr_byte(Pipeline *p,uint8_t v)
{
    if(!p||p->overflow)return false;
    if(p->n==8)
    {
        p->overflow=true;
        return false;
    }
    p->fifo[(p->head+p->n)%8U]=v;
    ++p->n;
    return true;
}
unsigned service(Pipeline *p,unsigned budget,Line line,void *ctx)
{
    if(!p||!line)return 0;
    if(p->overflow)
    {
        p->head=0;
        p->n=0;
        p->len=0;
        p->discard=true;
        p->overflow=false;
    }
    unsigned used=0;
    while(used<budget&&p->n)
    {
        uint8_t v=p->fifo[p->head];
        p->head=(p->head+1U)%8U;
        --p->n;
        ++used;
        if(v==10)
        {
            if(!p->discard&&p->len)line(ctx,p->line,p->len);
            p->len=0;
            p->discard=false;
        }
        else if(!p->discard)
        {
            if(p->len==4)
            {
                p->len=0;
                p->discard=true;
            }
            else p->line[p->len++]=v;
        }
    }
    return used;
}
