#include "module.h"

bool counts(uint32_t hz,uint32_t ns,uint32_t *out){if(!out||hz<1000000U||hz>200000000U||ns>100000U)return false;uint64_t p=(uint64_t)hz*ns;*out=(uint32_t)((p+999999999U)/1000000000U);return true;}
