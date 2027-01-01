#include "module.h"

bool average(uint32_t on,uint32_t off,unsigned duty,uint32_t *out){if(!out||duty>1000)return false;uint64_t p=(uint64_t)on*duty+(uint64_t)off*(1000U-duty);*out=(uint32_t)((p+500)/1000);return true;}
