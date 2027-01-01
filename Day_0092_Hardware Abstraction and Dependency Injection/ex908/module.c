#include "module.h"

bool pin_set(const Pin *p,bool on){return p&&p->write&&p->write(p->ctx,on!=p->active_low);}
