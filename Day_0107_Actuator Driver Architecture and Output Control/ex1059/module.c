#include "module.h"

bool start(Pulse *p,uint32_t now,uint32_t duration){if(!p||p->on||!duration||duration>100)return false;*p=(Pulse){true,now,duration};return true;}
bool step(Pulse *p,uint32_t now){if(p->on&&now-p->start>=p->duration)p->on=false;return p->on;}
