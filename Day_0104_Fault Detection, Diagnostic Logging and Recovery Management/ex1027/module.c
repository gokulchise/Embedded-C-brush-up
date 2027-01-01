#include "module.h"
#include <string.h>

bool input(Faults *f,unsigned id,bool on)
{
    if(!f||id>=4)return false;
    unsigned bit=1U<<id;
    if(on){if(!(f->active&bit)&&f->count[id]<UINT8_MAX)++f->count[id]; f->active|=bit;}
    else f->active&=~bit;
    return true;
}
