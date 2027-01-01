#include "module.h"
#include "demo.h"

static uint16_t median(uint16_t a,uint16_t b,uint16_t c){if(a>b){uint16_t t=a;a=b;b=t;}if(b>c)b=c;return a>b?a:b;}
void run_demo(void){unsigned n=0;for(unsigned a=0;a<32;++a)for(unsigned b=0;b<32;++b)for(unsigned c=0;c<32;++c){unsigned lo=a<b?a:b;lo=lo<c?lo:c;unsigned hi=a>b?a:b;hi=hi>c?hi:c;CHECK(median((uint16_t)a,(uint16_t)b,(uint16_t)c)==a+b+c-lo-hi);++n;}printf("%u median cases: PASS\n",n);}
