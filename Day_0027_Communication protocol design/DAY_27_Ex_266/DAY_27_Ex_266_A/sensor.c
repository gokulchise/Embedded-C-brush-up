#include "sensor.h"
#define ENABLE UINT32_C(1)
#define EVENTS (SENSOR_READY|SENSOR_ERROR)
static void write_word(Sensor *d,uint32_t word)
{ d->reg=(d->reg & ~ENABLE & ~(word & EVENTS)) | (word & ENABLE); }
void Sensor_Stop(Sensor *d) { if(d) { write_word(d,0U); d->initialized=false; } }
bool Sensor_Init(Sensor *d,unsigned budget)
{ if(!d || d->initialized) return false; write_word(d,ENABLE);
  for(unsigned i=0;i<budget;i++) { if(d->ready_after && i+1U>=d->ready_after) { d->initialized=true; return true; } }
  Sensor_Stop(d); return false; }
bool Sensor_Read(Sensor *d,uint16_t *out)
{ if(!d || !out || !d->initialized) return false;
  uint32_t snapshot=d->reg, events=snapshot & EVENTS;
  if(events) write_word(d,(snapshot & ENABLE)|events);
  if((events & SENSOR_ERROR) || !(events & SENSOR_READY)) return false;
  *out=d->sample; return true; }
