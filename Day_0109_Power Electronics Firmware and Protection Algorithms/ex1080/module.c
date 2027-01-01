#include "module.h"

bool limit(int temp,uint16_t *out){if(!out||temp< -40||temp>150)return false;*out=(uint16_t)(temp<=60?1000:temp>=90?0:(90-temp)*1000/30);return true;}
