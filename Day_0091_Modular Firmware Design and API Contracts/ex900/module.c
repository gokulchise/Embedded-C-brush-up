#include "module.h"

bool config_commit(Config *dst,const Config *c) { if(!dst||!c||c->low>=c->high||c->high>4095||!c->period) return false; *dst=*c; return true; }
