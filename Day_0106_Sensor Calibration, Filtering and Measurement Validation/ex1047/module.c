#include "module.h"
#include <string.h>

bool convert(uint16_t raw,uint16_t *out){
    if(!out||raw>4095)return false;
    *out=(uint16_t)(((uint32_t)raw*3300U+2047U)/4095U);return true;
}
