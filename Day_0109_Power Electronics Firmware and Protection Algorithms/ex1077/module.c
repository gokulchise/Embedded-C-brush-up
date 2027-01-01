#include "module.h"

bool convert(uint16_t raw,uint32_t *out){if(!out||raw>4095)return false;*out=((uint32_t)raw*400000U+2047U)/4095U;return true;}
