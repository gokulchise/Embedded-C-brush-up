#include "module.h"

bool request(Drive *d,Dir want){if(!d||(want!=OFF&&want!=FWD&&want!=REV))return false;d->want=want;return true;}
Dir step(Drive *d,uint32_t now){if(d->actual!=OFF&&d->actual!=d->want){d->actual=OFF;d->waiting=true;d->stamp=now;}if(d->waiting&&now-d->stamp>=3U)d->waiting=false;if(!d->waiting&&d->actual==OFF)d->actual=d->want;return d->actual;}
