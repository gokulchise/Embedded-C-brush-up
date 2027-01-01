#include "module.h"

bool adc_read(const Adc *a,unsigned ch,uint16_t *out){uint16_t v=0;if(!a||!a->read||!out||ch>=4||!a->read(a->ctx,ch,&v)||v>4095)return false;*out=v;return true;}
