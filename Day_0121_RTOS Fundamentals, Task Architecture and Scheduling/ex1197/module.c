#include "module.h"
#include <string.h>

bool configure(Task *out,Task candidate)
{
    if (!out || candidate.id>=4 || candidate.priority>=8 || !candidate.period || !candidate.budget || candidate.budget>candidate.period) return false;
    *out=candidate;
    return true;
}
