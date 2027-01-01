#include "module.h"
#include "demo.h"

typedef struct {uint32_t a[4];unsigned head,n;uint32_t lost;} Trace;
static void record(Trace *t,uint32_t v){
 if(t->n==4){t->a[t->head]=v;t->head=(t->head+1)%4;if(t->lost<UINT32_MAX)++t->lost;}
 else {t->a[(t->head+t->n)%4]=v;++t->n;}
}
static bool take(Trace *t,uint32_t *v){if(!t->n)return false;*v=t->a[t->head];t->head=(t->head+1)%4;--t->n;return true;}

void run_demo(void)
{
unsigned checks=0;
for(unsigned h=0;h<4096;++h){Trace t={0};uint32_t a[4]={0};unsigned n=0,lost=0;
 for(unsigned i=0;i<12;++i){if(h&(1U<<i)){record(&t,i);if(n==4){memmove(a,a+1,3*sizeof a[0]);--n;++lost;}a[n++]=i;}else{uint32_t v=999;CHECK(take(&t,&v)==(n!=0));if(n){CHECK(v==a[0]);--n;memmove(a,a+1,n*sizeof a[0]);}else CHECK(v==999);}CHECK(t.n==n&&t.lost==lost);for(unsigned j=0;j<n;++j)CHECK(t.a[(t.head+j)%4]==a[j]);++checks;}}
Trace t={.n=4,.lost=UINT32_MAX};record(&t,1);CHECK(t.lost==UINT32_MAX);printf("%u trace states: PASS\n",checks);
}
