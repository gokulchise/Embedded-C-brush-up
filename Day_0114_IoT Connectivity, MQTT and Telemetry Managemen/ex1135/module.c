#include "module.h"
#include <string.h>
#include <stdio.h>

bool begin(Flight *f,uint16_t id)
{
    if(!id||f->pending)return false;
    *f=(Flight){id,true,false,false};return true;
}
void reconnect(Flight *f,bool resumed)
{
    if(f->pending){f->resend=resumed;f->lost=!resumed;}
}
bool acknowledge(Flight *f,uint16_t id)
{
    if(!f->pending||f->lost||f->id!=id)return false;
    *f=(Flight){0};return true;
}
