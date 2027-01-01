#include "module.h"
#include <string.h>

unsigned propagate(unsigned failed)
{
    failed &= 15U;
    if(failed&1U) failed|=6U;
    if(failed&6U) failed|=8U;
    return failed;
}
