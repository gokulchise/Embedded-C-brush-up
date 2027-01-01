#include "module.h"
#include "demo.h"

typedef struct {uint16_t value;uint32_t revision;} Reading;
typedef bool (*Read)(void *,uint16_t *);
static bool refresh(Reading *r,Read read,void *ctx){uint16_t v=0;if(r->revision==UINT32_MAX||!read(ctx,&v)||v>4095)return false;*r=(Reading){v,r->revision+1};return true;}
typedef struct {uint16_t value;bool ok;unsigned calls;} Mock;
static bool read_mock(void *ctx,uint16_t *out){Mock *m=ctx;++m->calls;*out=m->value;return m->ok;}

void run_demo(void)
{
unsigned n=0;for(unsigned raw=0;raw<8192;++raw)for(unsigned ok=0;ok<2;++ok){Reading r={77,3};Mock m={(uint16_t)raw,ok!=0,0};bool valid=ok&&raw<=4095;CHECK(refresh(&r,read_mock,&m)==valid);CHECK(r.value==(valid?raw:77)&&r.revision==(valid?4U:3U)&&m.calls==1);++n;}Reading r={77,UINT32_MAX};Mock m={1,true,0};CHECK(!refresh(&r,read_mock,&m)&&m.calls==0);printf("%u publication fault cases: PASS\n",n);
}
