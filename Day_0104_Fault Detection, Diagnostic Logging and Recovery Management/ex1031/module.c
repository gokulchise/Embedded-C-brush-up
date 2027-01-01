#include "module.h"
#include <string.h>

bool admit(Limiter *l,unsigned id,uint32_t now)
{
    if(!l||id>=4)return false;
    unsigned bit=1U<<id;
    if((l->seen&bit)&&now-l->stamp[id]<5U){if(l->suppressed<UINT32_MAX)++l->suppressed;return false;}
    l->seen|=bit;l->stamp[id]=now;return true;
}
