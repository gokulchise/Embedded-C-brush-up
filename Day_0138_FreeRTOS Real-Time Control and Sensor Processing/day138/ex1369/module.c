#include "module.h"
#include "demo.h"

typedef struct {uint16_t a[4];unsigned head,n;uint32_t sum;} Filter;
static bool push(Filter *f,uint16_t v,uint16_t *out)
{
    if(!out||v>4095)return false;
    if(f->n==4)f->sum-=f->a[f->head];else ++f->n;
    f->a[f->head]=v;f->head=(f->head+1)%4;f->sum+=v;*out=(uint16_t)(f->sum/f->n);return true;
}
void run_demo(void){Filter f={0};uint16_t hist[4]={0};for(unsigned i=0;i<10000;++i){uint16_t v=(uint16_t)((i*971U)%4096U),o;hist[i%4]=v;unsigned n=i<4?i+1:4,sum=0;for(unsigned j=0;j<n;++j)sum+=hist[j];CHECK(push(&f,v,&o)&&o==sum/n);CHECK(!push(&f,4096,&o)&&o==sum/n);}puts("10000 rolling average updates: PASS");}
