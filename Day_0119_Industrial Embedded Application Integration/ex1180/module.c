#include "module.h"
#include <string.h>

uint16_t permit(uint16_t request,uint16_t thermal,uint16_t current,unsigned inhibits)
{
    if(inhibits || request>1000 || thermal>1000 || current>1000) return 0;
    uint16_t v=request<thermal?request:thermal;
    return v<current?v:current;
}
