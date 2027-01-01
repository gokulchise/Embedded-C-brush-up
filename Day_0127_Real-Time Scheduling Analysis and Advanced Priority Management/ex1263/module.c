#include "module.h"
#include <string.h>
bool slack(uint32_t release,uint32_t now,uint16_t deadline,uint16_t work,int64_t *out)
{
    if(!out||!deadline||now-release>INT32_MAX)return false;
    *out=(int64_t)deadline-(now-release)-work;
    return true;
}
