#include "module.h"

bool ramp(uint16_t current,uint16_t target,uint16_t *out){if(!out||current<10||current>1000||target<10||target>1000)return false;if(current>target)*out=(uint16_t)(current-target>5?current-5:target);else *out=(uint16_t)(target-current>5?current+5:target);return true;}
