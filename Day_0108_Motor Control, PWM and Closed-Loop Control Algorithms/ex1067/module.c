#include "module.h"

bool compare(uint16_t arr,uint16_t duty,uint32_t *out){if(!out||duty>1000)return false;*out=(((uint32_t)arr+1U)*duty+500U)/1000U;return true;}
