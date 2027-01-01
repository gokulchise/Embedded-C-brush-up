#include "module.h"
#include "demo.h"

static bool admit(uint32_t *last,uint32_t seq){if(!seq||seq<=*last)return false;*last=seq;return true;}
void run_demo(void){unsigned n=0;for(unsigned a=0;a<256;++a)for(unsigned b=0;b<256;++b){uint32_t last=a;CHECK(admit(&last,b)==(b>a));CHECK(last==(b>a?b:a));++n;}uint32_t last=UINT32_MAX;CHECK(!admit(&last,1));printf("%u replay admission cases: PASS\n",n);}
