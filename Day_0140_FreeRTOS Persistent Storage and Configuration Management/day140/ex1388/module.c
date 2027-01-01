#include "module.h"
#include "demo.h"

typedef struct {uint32_t rev;uint16_t setpoint;} Config;
static bool encode(Config c,uint8_t b[7]){if(!c.rev||c.setpoint>1000)return false;b[0]=1;for(unsigned i=0;i<4;++i)b[1+i]=(uint8_t)(c.rev>>(24-8*i));b[5]=(uint8_t)(c.setpoint>>8);b[6]=(uint8_t)c.setpoint;return true;}
static bool decode(const uint8_t b[7],Config *out){uint32_t r=0;for(unsigned i=1;i<=4;++i)r=(r<<8)|b[i];uint16_t s=(uint16_t)(((unsigned)b[5]<<8)|b[6]);if(b[0]!=1||!r||s>1000)return false;*out=(Config){r,s};return true;}
void run_demo(void){unsigned n=0;for(unsigned i=1;i<=64;++i)for(unsigned s=0;s<=1000;++s){Config c={UINT32_MAX-i,(uint16_t)s},o={0};uint8_t b[7];CHECK(encode(c,b)&&decode(b,&o)&&o.rev==c.rev&&o.setpoint==c.setpoint);b[0]=2;CHECK(!decode(b,&o)&&o.rev==c.rev&&o.setpoint==c.setpoint);++n;}printf("%u codec round trips: PASS\n",n);}
