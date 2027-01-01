#include "module.h"
#include <string.h>
static void push(Queue *q,uint16_t v)
{
    q->data[(q->head+q->n)%4]=v;
    ++q->n;
}
static void pop(Queue *q)
{
    q->head=(q->head+1)%4;
    --q->n;
}
bool acquire(Pipeline *p,uint16_t raw)
{
    if(!p)return false;
    if(raw>4095||p->input.n==4)
    {
        if(p->rejected<UINT32_MAX)++p->rejected;
        return false;
    }
    push(&p->input,raw);
    return true;
}
bool process(Pipeline *p)
{
    if(!p||!p->input.n||p->output.n==4)return false;
    uint16_t raw=p->input.data[p->input.head];
    uint16_t mv=(uint16_t)(((uint32_t)raw*3300U+2047U)/4095U);
    push(&p->output,mv);
    pop(&p->input);
    return true;
}
bool transmit(Pipeline *p,Send send,void *ctx)
{
    if(!p||!send||!p->output.n)return false;
    if(!send(ctx,p->output.data[p->output.head]))return false;
    pop(&p->output);
    return true;
}
