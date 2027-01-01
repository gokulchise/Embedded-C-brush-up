#include "module.h"

bool add(Charge *c,uint32_t ma,uint32_t ms){if(!c||c->rem>=3600)return false;uint64_t p=(uint64_t)ma*ms+c->rem;uint64_t q=p/3600;if(q>UINT64_MAX-c->uah)return false;c->uah+=q;c->rem=(uint32_t)(p%3600);return true;}
