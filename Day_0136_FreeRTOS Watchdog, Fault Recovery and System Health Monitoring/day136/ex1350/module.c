#include "module.h"
#include "demo.h"

typedef struct{unsigned active,latched,history;} Fault;
static void observe(Fault *f,unsigned m){f->active=m&7U;f->latched|=f->active;f->history|=f->active;}
static bool reset(Fault *f,bool authorized){if(!authorized||f->active)return false;f->latched=0;return true;}
void run_demo(void)
{
    unsigned n=0;for(unsigned a=0;a<8;++a)for(unsigned b=0;b<8;++b)for(unsigned c=0;c<8;++c)for(unsigned auth=0;auth<2;++auth){Fault f={0};observe(&f,a);observe(&f,b);observe(&f,c);bool ok=auth&&!c;CHECK(reset(&f,auth!=0)==ok);CHECK(f.latched==(ok?0:a|b|c)&&f.history==(a|b|c)&&f.active==c);++n;}
    printf("%u fault reset cases: PASS\n",n);
}
