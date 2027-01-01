#include "module.h"
#include "demo.h"

typedef struct {uint32_t generation;uint16_t id;bool active;} Flight;
static bool ack(Flight *f,uint32_t g,uint16_t id){if(!f->active||!id||g!=f->generation||id!=f->id)return false;f->active=false;return true;}
void run_demo(void){unsigned n=0;for(unsigned g=0;g<4;++g)for(unsigned id=1;id<=32;++id)for(unsigned a=0;a<4;++a)for(unsigned b=0;b<=32;++b){Flight f={g,(uint16_t)id,true};bool ok=g==a&&id==b;CHECK(ack(&f,a,(uint16_t)b)==ok&&f.active==!ok);++n;}printf("%u ACK correlations: PASS\n",n);}
