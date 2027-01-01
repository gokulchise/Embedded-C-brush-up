#include "module.h"
#include "demo.h"

typedef struct {unsigned bad,good;bool locked;} Fault;
static void sample(Fault *f,bool ok){if(ok){f->bad=0;if(f->good<2)++f->good;}else{f->good=0;if(f->bad<3)++f->bad;if(f->bad==3)f->locked=true;}}
static bool reset(Fault *f){if(!f->locked||f->good<2)return false;*f=(Fault){0};return true;}

void run_demo(void)
{
unsigned checks=0;for(unsigned h=0;h<6561;++h){Fault f={0};unsigned k=h,b=0,g=0;bool locked=false;for(unsigned i=0;i<8;++i){unsigned op=k%3;k/=3;if(op==2){bool ok=locked&&g>=2;CHECK(reset(&f)==ok);if(ok){locked=false;b=0;g=0;}}else{sample(&f,op==1);if(op==1){b=0;if(g<2)++g;}else{g=0;if(b<3)++b;if(b>=3)locked=true;}}CHECK(f.bad==b&&f.good==g&&f.locked==locked);++checks;}}printf("%u qualified fault states: PASS\n",checks);
}
