#include "module.h"

bool init(Service *s,Hal h,uint32_t period){if(!s||!h.now||!h.read||!period||period>INT32_MAX)return false;*s=(Service){.hal=h,.period=period,.last=h.now(h.ctx)};return true;}
Result step(Service *s){uint32_t now=s->hal.now(s->hal.ctx);if((uint32_t)(now-s->last)<s->period)return IDLE;s->last=now;uint16_t raw=0;if(!s->hal.read(s->hal.ctx,&raw)||raw>4095){if(s->failures<UINT8_MAX)++s->failures;return SAMPLE_ERROR;}s->raw=raw;s->stamp=now;s->valid=true;s->failures=0;return SAMPLE_OK;}
bool latest(const Service *s,uint32_t max_age,uint16_t *out){if(!s||!out||!s->valid||max_age>INT32_MAX||(uint32_t)(s->hal.now(s->hal.ctx)-s->stamp)>max_age)return false;*out=s->raw;return true;}
