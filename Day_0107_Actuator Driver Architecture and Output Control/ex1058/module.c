#include "module.h"

bool update(Bank *b,uint8_t mask,uint8_t value) {
    if(!b||!b->write||(mask&240U)||(value & (uint8_t)~mask))return false;
    uint8_t next=(uint8_t)((b->value & (uint8_t)~mask)|value);
    if(!b->write(b->ctx,next))return false;
    b->value=next;return true;
}
