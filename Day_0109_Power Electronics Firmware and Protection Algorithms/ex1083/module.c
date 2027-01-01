#include "module.h"

bool valid(uint32_t period,uint32_t high,uint32_t low,uint32_t guard){if(!period||!guard||guard>period/2U)return false;uint32_t available=period-2U*guard;return high<=available&&low<=available-high;}
