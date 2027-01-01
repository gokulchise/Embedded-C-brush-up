#include "module.h"
#include <string.h>
bool release(Buffer *b)
{
    if(!b||!b->held)return false;
    memset(b->data,0,sizeof b->data);
    b->held=false;
    return true;
}
