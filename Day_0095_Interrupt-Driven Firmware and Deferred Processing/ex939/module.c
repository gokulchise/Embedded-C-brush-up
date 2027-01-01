#include "module.h"
bool enter(Irq *i)
{
    bool p=i->enabled;
    i->enabled=false;
    return p;
}
void leave(Irq *i,bool previous)
{
    i->enabled=previous;
}
