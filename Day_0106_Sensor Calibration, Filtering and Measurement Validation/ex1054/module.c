#include "module.h"
#include <string.h>

bool feed(Detector *d,uint16_t x){
    if(!d||x>4095)return false;
    if(!d->run||x!=d->last){d->last=x;d->run=1;}else if(d->run<4)++d->run;
    d->stuck=d->run==4;return true;
}
