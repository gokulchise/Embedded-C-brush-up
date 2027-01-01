#include "sensor.h"
static bool valid_config(Config c){return c.period>=1&&c.period<=1000&&c.freshness>=c.period&&c.freshness<=5000;}
bool Sensor_Init(Sensor *s,Config cfg,Backend io){if(!s||!valid_config(cfg)||!io.now||!io.read)return false;*s=(Sensor){.cfg=cfg,.io=io,.initialized=true};return true;}
bool Sensor_Configure(Sensor *s,Config cfg){if(!s||!s->initialized||!valid_config(cfg))return false;s->cfg=cfg;return true;}
PollResult Sensor_Poll(Sensor *s){if(!s||!s->initialized)return INVALID;uint32_t now=s->io.now(s->io.ctx);if(s->attempted&&(uint32_t)(now-s->attempt)<s->cfg.period)return NOT_DUE;s->attempt=now;s->attempted=true;int32_t v=0;if(!s->io.read(s->io.ctx,&v))return READ_FAILED;s->value=v;s->stamp=now;s->valid=true;return UPDATED;}
bool Sensor_Get(const Sensor *s,int32_t *out){if(!s||!out||!s->initialized||!s->valid||(uint32_t)(s->io.now(s->io.ctx)-s->stamp)>=s->cfg.freshness)return false;*out=s->value;return true;}
