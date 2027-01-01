#include "module.h"
#include <string.h>

bool latest(const Sample *s,uint32_t now,uint32_t limit,uint16_t *out){
    if(!s||!out||!s->valid||limit>INT32_MAX||now-s->stamp>limit)return false;
    *out=s->raw;return true;
}
