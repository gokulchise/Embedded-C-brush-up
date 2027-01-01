#include "module.h"

bool step(Thermal *t,unsigned i){if(!t||i>100||t->load>1000)return false;uint32_t sq=(uint32_t)i*i;if(sq>100){uint32_t d=sq-100;t->load=d>1000-t->load?1000:t->load+d;}else if(sq<100)t->load=t->load>20?t->load-20:0;return true;}
