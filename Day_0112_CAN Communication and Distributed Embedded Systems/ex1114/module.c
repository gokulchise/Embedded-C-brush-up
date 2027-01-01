#include "module.h"
#include <string.h>
void trip(Bus *b,uint32_t now)
{
    b->state=OFF;
    b->stamp=now;
}
bool recover(Bus *b,uint32_t now,bool backend_ok)
{
    if(b->state!=OFF||now-b->stamp<10U||!backend_ok)return false;
    b->state=RECOVERED;
    return true;
}
bool enable(Bus *b)
{
    if(b->state!=RECOVERED)return false;
    b->state=READY;
    return true;
}
