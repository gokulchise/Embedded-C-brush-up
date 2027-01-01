#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Consistent telemetry snapshot */
typedef struct{bool valid;uint32_t tick;uint16_t value;} Sample;
typedef struct{unsigned n;uint32_t sum;uint16_t min,max;} Stats;
static bool snapshot(const Sample a[4],uint32_t now,uint32_t age,Stats *out){if(!out)return false;Stats s={0,0,UINT16_MAX,0};for(size_t i=0;i<4;i++)if(a[i].valid&&(uint32_t)(now-a[i].tick)<=age){uint16_t v=a[i].value;++s.n;s.sum+=v;if(v<s.min)s.min=v;if(v>s.max)s.max=v;}if(!s.n)return false;*out=s;return true;}

int main(void)
{
for(unsigned m=0;m<256;m++){Sample a[4];unsigned x=m,n=0;uint32_t sum=0;uint16_t lo=UINT16_MAX,hi=0;for(unsigned i=0;i<4;i++){unsigned c=x%4;x/=4;a[i]=(Sample){(c&1U)!=0,(c&2U)?UINT32_MAX-3U:UINT32_MAX-10U,(uint16_t)(i*100)};if(c==3){++n;sum+=i*100;if(i*100<lo)lo=(uint16_t)(i*100);hi=(uint16_t)(i*100);}}Stats s={99,99,99,99};assert(snapshot(a,2,6,&s)==(n!=0));if(n)assert(s.n==n&&s.sum==sum&&s.min==lo&&s.max==hi);else assert(s.n==99&&s.sum==99);}puts("256 freshness/validity states; empty rollback: PASS");
return 0;
}
