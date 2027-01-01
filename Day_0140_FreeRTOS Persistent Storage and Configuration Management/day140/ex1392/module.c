#include "module.h"
#include "demo.h"

static bool program(uint8_t *cell,uint8_t v){if((*cell&v)!=v)return false;*cell=v;return true;}
void run_demo(void){unsigned n=0;for(unsigned a=0;a<256;++a)for(unsigned b=0;b<256;++b){uint8_t c=(uint8_t)a;bool ok=(a&b)==b;CHECK(program(&c,(uint8_t)b)==ok&&c==(ok?b:a));++n;}printf("%u flash transitions: PASS\n",n);}
