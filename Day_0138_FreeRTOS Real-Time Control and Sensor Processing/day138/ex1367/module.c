#include "module.h"
#include "demo.h"

typedef struct {uint32_t stamp;uint16_t raw;unsigned channel;bool valid;} Sample;
static bool accept(Sample s,uint32_t now){return s.valid&&s.raw<=4095&&s.channel<3&&now-s.stamp<8;}
void run_demo(void){unsigned n=0;for(unsigned a=0;a<16;++a)for(unsigned c=0;c<4;++c)for(unsigned v=0;v<2;++v)for(unsigned r=4090;r<4100;++r){uint32_t t=UINT32_MAX-3;CHECK(accept((Sample){t,(uint16_t)r,c,v!=0},t+a)==(v&&r<=4095&&c<3&&a<8));++n;}printf("%u sample validations: PASS\n",n);}
