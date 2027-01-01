#include "module.h"
#include <string.h>

bool freeze(Frame *f,unsigned id,const Reading *r)
{
    if(!f||!r||f->valid||id>=4||r->voltage>4095||r->current>4095)return false;
    *f=(Frame){true,id,*r};return true;
}
