#include "module.h"
#include <string.h>

bool extent(size_t count, size_t width, size_t header, size_t *out)
{
    if (!out || !width || count > (SIZE_MAX - header) / width)
        return false;
    *out = count * width + header;
    return true;
}
