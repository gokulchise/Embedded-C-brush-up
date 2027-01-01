#include "module.h"
#include "demo.h"

static int32_t clamp(int32_t v){return v<0?0:v>1000?1000:v;}
static bool step(int32_t *integral,int32_t error,uint16_t *out)
{
    if(!integral||!out||error < -1000||error>1000||*integral<0||*integral>1000)return false;
    int32_t candidate=clamp(*integral+error),u=2*error+candidate;
    if(!((u>1000&&error>0)||(u<0&&error<0)))*integral=candidate;
    *out=(uint16_t)clamp(2*error+*integral);return true;
}
void run_demo(void){unsigned n=0;for(int32_t i=0;i<=1000;i+=10)for(int32_t e=-1000;e<=1000;e+=10){int32_t v=i;uint16_t o;CHECK(step(&v,e,&o));CHECK(v>=0&&v<=1000&&o<=1000);int32_t c=clamp(i+e);CHECK(v==((2*e+c>1000&&e>0)||(2*e+c<0&&e<0)?i:c));CHECK(o==clamp(2*e+v));++n;}printf("%u PI controller cases: PASS\n",n);}
