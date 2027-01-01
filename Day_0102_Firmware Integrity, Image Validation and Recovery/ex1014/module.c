#include "module.h"
#include <string.h>

bool confirm(Boot *b,unsigned slot,uint32_t token,bool healthy)
{
    if(!b || !b->trial || !healthy || slot!=b->slot || token!=b->token)return false;
    b->trial=false;b->confirmed=true;return true;
}
