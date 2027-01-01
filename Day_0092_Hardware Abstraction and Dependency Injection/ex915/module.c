#include "module.h"

bool read_retry(Read fn,void *ctx,unsigned attempts,uint16_t *out){if(!fn||!out||attempts>5)return false;for(unsigned i=0;i<attempts;i++){uint16_t tmp=0;if(fn(ctx,&tmp)){*out=tmp;return true;}}return false;}
