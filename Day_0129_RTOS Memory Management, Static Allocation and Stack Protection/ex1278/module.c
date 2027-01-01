#include "module.h"
#include <string.h>
bool stack_ok(size_t offset,size_t n,size_t extent,size_t reserved)
{
    return reserved<=extent&&offset>=reserved&&offset<=extent&&n>=64&&n<=extent-offset&&offset%8==0&&n%8==0;
}
