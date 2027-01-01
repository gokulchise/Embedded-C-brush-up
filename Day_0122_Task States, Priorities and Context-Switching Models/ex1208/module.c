#include "module.h"
#include <string.h>

bool preempt(bool running,unsigned current,bool ready,unsigned candidate)
{
    return ready && candidate<8 && (!running || (current<8 && candidate<current));
}
