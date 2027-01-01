#include "module.h"
#include <string.h>

void update(Inhibit *s,bool fault) { s->active=fault; if(fault) s->latched=true; }
bool acknowledge(Inhibit *s) { if(s->active) return false; s->latched=false; return true; }
bool permitted(const Inhibit *s) { return !s->latched && !s->active; }
