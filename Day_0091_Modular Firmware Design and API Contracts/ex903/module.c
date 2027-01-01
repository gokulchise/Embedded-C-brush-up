#include "module.h"

bool apply(unsigned version,size_t size,const Request *r,uint16_t *p){if(!r||!p||version!=1||size!=sizeof *r)return false; if(r->version!=version||r->size!=size||!r->period)return false; *p=r->period; return true;}
