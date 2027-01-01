#include "module.h"
#include <string.h>
bool valid(Frame f)
{
    return f.id<=0x7FF && f.len<=8;
}
