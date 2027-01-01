#include "module.h"

bool configure(Config *dst, Config candidate)
{
    if (!dst || candidate.low >= candidate.high || candidate.high > 4095U ||
        !candidate.period || candidate.period > 1000U) return false;
    *dst = candidate;
    return true;
}
