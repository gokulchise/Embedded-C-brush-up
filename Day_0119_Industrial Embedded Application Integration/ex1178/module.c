#include "module.h"
#include <string.h>

bool allowed(Mode mode,Command cmd,bool healthy)
{
    if((unsigned)mode>FAULT || (unsigned)cmd>RESET) return false;
    switch(cmd) {
    case READ: case STOP: return true;
    case CONFIG: return mode==READY;
    case START: return mode==READY && healthy;
    case RESET: return mode==FAULT && healthy;
    default: return false;
    }
}
