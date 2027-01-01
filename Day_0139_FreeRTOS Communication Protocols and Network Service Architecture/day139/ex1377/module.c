#include "module.h"
#include "demo.h"

typedef struct {uint8_t data[4]; unsigned len,n;} Parser;
static bool push(Parser *p,uint8_t b){if(!p->len){if(b>=1&&b<=4){p->len=b;p->n=0;}return false;}p->data[p->n++]=b;if(p->n==p->len){p->len=0;return true;}return false;}
void run_demo(void){unsigned cases=0;for(unsigned len=1;len<=4;++len)for(unsigned v=0;v<256;++v){Parser p={0};CHECK(!push(&p,0));CHECK(!push(&p,5));CHECK(!push(&p,(uint8_t)len));for(unsigned j=0;j<len;++j)CHECK(push(&p,(uint8_t)(v+j))==(j+1==len));for(unsigned j=0;j<len;++j)CHECK(p.data[j]==(uint8_t)(v+j));++cases;}printf("%u frame cases: PASS\n",cases);}
