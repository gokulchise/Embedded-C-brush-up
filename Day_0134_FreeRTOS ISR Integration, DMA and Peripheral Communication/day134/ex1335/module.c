#include "module.h"
#include "demo.h"

typedef struct {uint8_t data[4];unsigned n;bool discard;} Parser;
void lost(Parser *p){p->n=0;p->discard=true;}
bool byte(Parser *p,uint8_t v,unsigned *len)
{
    if(v==10){bool ok=!p->discard&&p->n!=0;if(ok)*len=p->n;p->n=0;p->discard=false;return ok;}
    if(!p->discard){if(p->n==4)lost(p);else p->data[p->n++]=v;}
    return false;
}
void run_demo(void)
{
    for(unsigned n=0;n<=8;++n)for(unsigned k=0;k<=8;++k){Parser p={0};unsigned len=99;for(unsigned i=0;i<n;++i)CHECK(!byte(&p,65,&len));lost(&p);for(unsigned i=0;i<k;++i)CHECK(!byte(&p,66,&len));CHECK(!byte(&p,10,&len)&&len==99);CHECK(!byte(&p,67,&len));CHECK(byte(&p,10,&len)&&len==1);}
    puts("81 UART loss/recovery scenarios: PASS");
}
