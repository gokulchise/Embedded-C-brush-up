#include "module.h"

Status service_init(Service *s,Config c){if(!s||c.low>=c.high||c.high>4095)return S_INVALID; if(s->ready)return S_STATE; *s=(Service){.cfg=c,.ready=true}; return S_OK;}
Status service_feed(Service *s,uint16_t raw){if(!s||raw>4095)return S_INVALID;if(!s->ready)return S_STATE; s->latest.raw=raw; if(raw>=s->cfg.high)s->latest.active=true; else if(raw<=s->cfg.low)s->latest.active=false; s->valid=true;return S_OK;}
Status service_read(const Service *s,Reading *out){if(!s||!out)return S_INVALID;if(!s->ready)return S_STATE;if(!s->valid)return S_EMPTY;*out=s->latest;return S_OK;}
Status service_stop(Service *s){if(!s)return S_INVALID;if(!s->ready)return S_STATE;*s=(Service){0};return S_OK;}
