#include "module.h"
#include "demo.h"

typedef struct {uint32_t b[8];uint32_t n;} Hist;
static bool add_sample(Hist *h,uint32_t v){if(h->n==UINT32_MAX)return false;unsigned i=v/10>7?7:v/10;++h->b[i];++h->n;return true;}
static bool percentile(const Hist *h,unsigned p,unsigned *bin){if(!h->n||!p||p>100)return false;uint64_t rank=((uint64_t)h->n*p+99)/100,seen=0;for(unsigned i=0;i<8;++i){seen+=h->b[i];if(seen>=rank){*bin=i;return true;}}return false;}

void run_demo(void)
{
unsigned cases=0;for(unsigned k=0;k<256;++k){Hist h={0};unsigned sorted[8],n=0;for(unsigned i=0;i<8;++i)if(k&(1U<<i)){CHECK(add_sample(&h,i*10+9));sorted[n++]=i;}for(unsigned p=1;p<=100;++p){unsigned b=99;CHECK(percentile(&h,p,&b)==(n!=0));if(n)CHECK(b==sorted[(n*p+99)/100-1]);else CHECK(b==99);++cases;}}printf("%u percentile decisions: PASS\n",cases);
}
