#include "module.h"
#include <string.h>

bool transition(State *s,Event e)
{
    if(!s) return false;
    if(e==FAIL) { *s=FAULT; return true; }
    if(*s==OFF && e==INIT) *s=READY;
    else if(*s==READY && e==START) *s=RUNNING;
    else if(*s==RUNNING && e==STOP) *s=READY;
    else if(*s==FAULT && e==RESET) *s=OFF;
    else return false;
    return true;
}
