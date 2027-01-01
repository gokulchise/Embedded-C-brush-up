#include "device.h"
static const Device defaults={100U,0,false};
void Device_Init(Device *d){if(d)*d=defaults;}
bool Device_SetInterval(Device *d,uint32_t ms){if(!d || ms<10U || ms>1000U)return false;d->interval=ms;return true;}
bool Device_Sample(Device *d,int32_t value){if(!d || value< -400 || value>1250)return false;d->last=value;d->valid=true;return true;}
