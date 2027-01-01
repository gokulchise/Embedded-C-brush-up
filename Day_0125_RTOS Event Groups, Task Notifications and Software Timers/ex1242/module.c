#include "module.h"
#include <string.h>
uint32_t poll(Timer *t,uint32_t now)
{
    if(!t||!t->period||t->period>INT32_MAX)return 0;
    uint32_t n=(now-t->phase)/t->period;
    t->phase+=n*t->period;
    return n;
}
