#include "module.h"

bool transition(State *s,Event e) { if(!s) return false; if(*s==OFF&&e==INIT) *s=READY; else if(*s==READY&&e==START) *s=RUN; else if(*s==RUN&&e==STOP) *s=READY; else if(*s==READY&&e==DEINIT) *s=OFF; else return false; return true; }
