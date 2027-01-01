#include "module.h"
#include <string.h>
#include <stdio.h>

bool enqueue(Outbox *o,uint16_t raw)
{
    if(raw>4095||o->n==4)return false;
    o->data[(o->head+o->n)%4U]=raw;++o->n;return true;
}
void connect(Outbox *o,bool resumed)
{
    if(o->online)return;
    o->online=true;o->sent=false;
    if(!resumed){o->id=0;o->dup=false;}
    else o->dup=o->id!=0;
}
void disconnect(Outbox *o){o->online=false;o->sent=false;}
bool next(Outbox *o,Publish *p)
{
    if(!p||!o->online||!o->n||o->sent)return false;
    if(!o->id){o->last=o->last==UINT16_MAX?1U:(uint16_t)(o->last+1U);o->id=o->last;o->dup=false;}
    *p=(Publish){o->id,o->data[o->head],o->dup};o->sent=true;return true;
}
bool ack(Outbox *o,uint16_t id)
{
    if(!o->online||!o->sent||!id||id!=o->id)return false;
    o->head=(o->head+1U)%4U;--o->n;o->id=0;o->sent=false;o->dup=false;return true;
}
