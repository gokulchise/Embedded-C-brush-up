#ifndef SENSOR_H
#define SENSOR_H
#include <stdbool.h>
#include <stdint.h>
#define SENSOR_READY UINT32_C(0x10)
#define SENSOR_ERROR UINT32_C(0x40)
typedef struct { uint32_t reg; unsigned ready_after; uint16_t sample; bool initialized; } Sensor;
bool Sensor_Init(Sensor *,unsigned);
bool Sensor_Read(Sensor *,uint16_t *);
void Sensor_Stop(Sensor *);
#endif
