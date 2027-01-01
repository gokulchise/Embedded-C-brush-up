#include "module.h"

uint16_t control(int32_t error,uint16_t gain){int64_t v=(int64_t)error*gain;return v<=0?0:v>=1000?1000:(uint16_t)v;}
