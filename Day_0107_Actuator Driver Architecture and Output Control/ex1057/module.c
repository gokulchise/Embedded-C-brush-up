#include "module.h"

bool set(Output *o, bool on) {
    if (!o || !o->write || !o->write(o->ctx, on != o->active_low)) return false;
    o->on = on;
    return true;
}
