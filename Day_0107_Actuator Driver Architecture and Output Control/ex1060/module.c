#include "module.h"

bool slew(uint16_t current,uint16_t target,uint16_t limit,uint16_t *out){if(!out||!limit||current>1000||target>1000)return false;unsigned gap=current>target?current-target:target-current;unsigned delta=gap<limit?gap:limit;*out=(uint16_t)(current>target?current-delta:current+delta);return true;}
