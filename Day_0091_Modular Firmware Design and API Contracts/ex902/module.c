#include "module.h"

bool publish(Snapshot *s,uint16_t raw) { if(!s||raw>4095||s->revision==UINT32_MAX) return false; *s=(Snapshot){raw,s->revision+1U,true}; return true; }
bool snapshot(const Snapshot *s,Snapshot *out){if(!s||!out||!s->valid)return false; *out=*s; return true;}
