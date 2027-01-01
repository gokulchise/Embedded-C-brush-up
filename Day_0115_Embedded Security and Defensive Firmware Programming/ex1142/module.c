#include "module.h"
#include <string.h>

void reset(Quota *q,unsigned budget)
{
    q->left=budget;
}
bool reserve(Quota *q,unsigned units)
{
    if(!q || !units || units>q->left) return false;
    q->left-=units;
    return true;
}
