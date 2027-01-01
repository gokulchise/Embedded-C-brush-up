#include "module.h"

bool add(Energy *e,uint32_t uw,uint32_t ms){if(!e||e->rem>=1000)return false;uint64_t p=(uint64_t)uw*ms+e->rem;uint64_t q=p/1000U;if(q>UINT64_MAX-e->uj)return false;e->uj+=q;e->rem=(uint32_t)(p%1000U);return true;}
