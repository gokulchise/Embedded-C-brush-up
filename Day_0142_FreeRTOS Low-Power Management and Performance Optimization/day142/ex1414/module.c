#include "module.h"
#include "demo.h"

typedef struct {unsigned next;uint32_t sum;} Work;
static unsigned slice(Work *w,const uint16_t a[16],unsigned budget){
 unsigned used=0;while(used<budget&&w->next<16){w->sum+=a[w->next++];++used;}return used;
}

void run_demo(void)
{
unsigned cases=0;uint16_t a[16];for(unsigned i=0;i<16;++i)a[i]=(uint16_t)(i*100);
for(unsigned start=0;start<=16;++start)for(unsigned b=0;b<=32;++b){Work w={start,0};unsigned n=b<16-start?b:16-start;uint32_t ref=0;for(unsigned j=start;j<start+n;++j)ref+=a[j];CHECK(slice(&w,a,b)==n&&w.next==start+n&&w.sum==ref);++cases;}
Work w={0};while(w.next<16)CHECK(slice(&w,a,3)>0);CHECK(w.sum==12000);printf("%u bounded work slices: PASS\n",cases);
}
