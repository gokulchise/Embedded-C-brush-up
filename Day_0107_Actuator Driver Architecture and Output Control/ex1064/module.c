#include "module.h"

bool set(Pwm *p,uint16_t request){if(!p||!p->write||request>1000||p->limit>1000)return false;uint16_t v=request<p->limit?request:p->limit;if(!p->write(p->ctx,v))return false;p->applied=v;return true;}
