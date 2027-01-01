#include "device.h"
#include <stddef.h>
struct Device {int value;};
static Device instances[2];
Device *device_get(unsigned i){return i<2?&instances[i]:NULL;}
bool device_set(Device *d,int value){if(!d||value<0)return false;d->value=value;return true;}
int device_read(const Device *d){return d?d->value:-1;}
