#include "module.h"

void counter_reset(Counter *c) { c->value=0; }
void counter_inc(Counter *c) { if(c->value<UINT16_MAX) ++c->value; }
