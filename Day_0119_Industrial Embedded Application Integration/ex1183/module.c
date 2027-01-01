#include "module.h"
#include <string.h>

Output select_output(bool fill,bool drain,bool inhibited)
{
    if(inhibited || fill==drain) return NONE;
    return fill?FILL:DRAIN;
}
