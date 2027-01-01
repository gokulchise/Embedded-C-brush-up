#include "module.h"
#include <string.h>

bool init(Slice *s,unsigned quantum)
{
    if(!s || !quantum || quantum>8) return false;
    *s=(Slice){quantum,quantum}; return true;
}
bool tick(Slice *s)
{
    if(!s || !s->left || s->left>s->quantum || s->quantum>8) return false;
    if(--s->left) return false;
    s->left=s->quantum; return true;
}
