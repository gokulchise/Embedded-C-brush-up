#ifndef DEVICE_H
#define DEVICE_H
#include <stdbool.h>
typedef struct Device Device;
Device *device_get(unsigned i);
bool device_set(Device *d,int value);
int device_read(const Device *d);
#endif
