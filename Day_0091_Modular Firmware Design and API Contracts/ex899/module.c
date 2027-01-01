#include "module.h"

struct Meter { bool used; unsigned value; };
static Meter pool[2];
Meter *meter_acquire(void) { for(size_t i=0;i<2;i++) if(!pool[i].used) { pool[i]=(Meter){true,0}; return &pool[i]; } return NULL; }
void meter_release(Meter *m) { if(m) m->used=false; }
bool meter_add(Meter *m,unsigned v) { if(!m || !m->used || v>UINT_MAX-m->value) return false; m->value+=v; return true; }
unsigned meter_value(const Meter *m) { return m->value; }
