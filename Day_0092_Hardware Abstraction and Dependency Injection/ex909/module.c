#include "module.h"

bool expired(const Clock *c,uint32_t start,uint32_t delay){return (uint32_t)(c->now(c->ctx)-start)>=delay;}
