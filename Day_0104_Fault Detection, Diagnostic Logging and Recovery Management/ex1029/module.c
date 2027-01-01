#include "module.h"
#include <string.h>

bool capture(First *f,unsigned id,uint32_t tick)
{
    if(!f||id>=8||f->valid)return false;
    *f=(First){true,id,tick};return true;
}
void clear(First *f){*f=(First){0};}
