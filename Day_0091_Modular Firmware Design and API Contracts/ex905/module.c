#include "module.h"

bool update(Config *c,uint32_t expected,uint16_t p){if(!c||!p||c->rev!=expected||c->rev==UINT32_MAX)return false; c->period=p;++c->rev;return true;}
