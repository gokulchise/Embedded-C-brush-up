#include "module.h"
#include <string.h>

int clamp(int v)
{
    if(v<-100) return -100;
    if(v>100) return 100;
    return v;
}
