#include "module.h"

bool output_set(Output *o,bool on){if(!o||!o->write||!o->write(o->ctx,on))return false;o->on=on;return true;}
