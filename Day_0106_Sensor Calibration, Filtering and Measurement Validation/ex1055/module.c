#include "module.h"
#include <string.h>

bool feed(Alarm *a,uint16_t raw){
    if(!a||raw>4095)return false;
    bool qualify=a->active?raw<=2500:raw>=3000;
    if(!qualify)a->n=0;else if(++a->n==(a->active?2U:3U)){a->active=!a->active;a->n=0;}
    return true;
}
