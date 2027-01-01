#include "module.h"

Event feed(Button *b, bool pressed, uint32_t now)
{
    if (pressed && !b->down) { *b=(Button){true,false,now}; return NONE; }
    if (!b->down) return NONE;
    Event e=NONE;
    if (!b->emitted && now-b->start>=5U) { b->emitted=true; e=LONG; }
    if (!pressed) { if (!b->emitted) e=SHORT; b->down=false; }
    return e;
}
