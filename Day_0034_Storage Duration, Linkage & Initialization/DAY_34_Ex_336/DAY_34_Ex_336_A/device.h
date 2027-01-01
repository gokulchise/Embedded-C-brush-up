#ifndef DEVICE_H
#define DEVICE_H
#include <stdbool.h>
#include <stdint.h>
typedef struct {uint32_t interval; int32_t last; bool valid;} Device;
void Device_Init(Device *d);
bool Device_SetInterval(Device *d,uint32_t ms);
bool Device_Sample(Device *d,int32_t value);
#endif
