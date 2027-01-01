#include "module.h"
#include <string.h>

Decision window(uint32_t now, uint32_t last)
{
    uint32_t d = now - last;
    return d < 3U ? EARLY : d < 8U ? ALLOWED : LATE;
}
