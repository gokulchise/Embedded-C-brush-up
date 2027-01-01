#include "module.h"
#include <string.h>

bool beat(Heartbeat *h, uint8_t seq, uint32_t now)
{
    if (!h) return false;
    uint8_t d = (uint8_t)(seq - h->seq);
    if (h->valid && (!d || d >= 128)) return false;
    *h = (Heartbeat){seq, now, true};
    return true;
}
