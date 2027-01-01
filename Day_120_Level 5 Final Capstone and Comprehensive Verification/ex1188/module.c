#include "module.h"
#include <string.h>

bool may_feed(unsigned votes,bool fresh,bool output_known,bool critical)
{
    return votes==7U && fresh && output_known && !critical;
}
