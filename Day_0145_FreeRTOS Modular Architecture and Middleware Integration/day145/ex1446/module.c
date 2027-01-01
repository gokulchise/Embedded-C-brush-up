#include "module.h"
#include "demo.h"

typedef struct {uint32_t expected,id;uint16_t value;} Request;
typedef struct {uint32_t id,revision;bool ok;} Reply;
typedef struct {QueueHandle_t in,out;uint32_t revision;uint16_t value;} Service;
typedef bool (*Apply)(void *,uint16_t);
static bool step(Service *s,Apply apply,void *ctx){if(uxQueueMessagesWaiting(s->out)>=2)return false;Request r;if(xQueueReceive(s->in,&r,0)!=pdPASS)return false;bool ok=r.expected==s->revision&&s->revision!=UINT32_MAX&&r.value<=1000&&apply(ctx,r.value);if(ok){++s->revision;s->value=r.value;}Reply reply={r.id,s->revision,ok};CHECK(xQueueSend(s->out,&reply,0)==pdPASS);return true;}
static bool apply_mock(void *ctx,uint16_t v){(void)v;return *(bool *)ctx;}

void run_demo(void)
{
static StaticQueue_t cb[2];static uint8_t in[2*sizeof(Request)],out[2*sizeof(Reply)];unsigned checks=0;for(unsigned h=0;h<46656;++h){Service s={xQueueCreateStatic(2,sizeof(Request),in,&cb[0]),xQueueCreateStatic(2,sizeof(Reply),out,&cb[1]),0,0};CHECK(s.in&&s.out);Request rq[2];Reply rp[2];unsigned ni=0,no=0,k=h;uint32_t rev=0;uint16_t value=0;for(unsigned j=0;j<6;++j){unsigned op=k%6;k/=6;if(op<3){Request r={op==0?rev:rev+1,j,op==2?1001:(uint16_t)(j+1)};CHECK(xQueueSend(s.in,&r,0)==(ni<2?pdPASS:pdFAIL));if(ni<2)rq[ni++]=r;}else if(op<5){bool ok=op==3;bool ready=ni&&no<2;CHECK(step(&s,apply_mock,&ok)==ready);if(ready){Request r=rq[0];--ni;memmove(rq,rq+1,ni*sizeof rq[0]);bool accepted=r.expected==rev&&r.value<=1000&&ok;if(accepted){++rev;value=r.value;}rp[no++]=(Reply){r.id,rev,accepted};}}else{Reply r;CHECK(xQueueReceive(s.out,&r,0)==(no?pdPASS:pdFAIL));if(no){CHECK(r.id==rp[0].id&&r.revision==rp[0].revision&&r.ok==rp[0].ok);--no;memmove(rp,rp+1,no*sizeof rp[0]);}}CHECK(s.revision==rev&&s.value==value&&uxQueueMessagesWaiting(s.in)==ni&&uxQueueMessagesWaiting(s.out)==no);++checks;}}printf("%u middleware service states: PASS\n",checks);
}
