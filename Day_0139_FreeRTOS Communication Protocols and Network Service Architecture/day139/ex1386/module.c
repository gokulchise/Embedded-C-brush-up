#include "module.h"
#include "demo.h"

typedef struct {uint32_t id;uint16_t value;} Msg;
typedef struct {QueueHandle_t q;uint32_t generation;bool online,flight;} Outbox;
static bool connect(Outbox *o){if(o->online||o->generation==UINT32_MAX)return false;++o->generation;o->online=true;return true;}
static void disconnect(Outbox *o){o->online=false;o->flight=false;}
static bool begin(Outbox *o,Msg *m){if(!o->online||o->flight||xQueuePeek(o->q,m,0)!=pdPASS)return false;o->flight=true;return true;}
static bool ack(Outbox *o,uint32_t g,uint32_t id){Msg m;if(!o->online||!o->flight||g!=o->generation||xQueuePeek(o->q,&m,0)!=pdPASS||m.id!=id)return false;CHECK(xQueueReceive(o->q,&m,0)==pdPASS);o->flight=false;return true;}
void run_demo(void){unsigned n=0;static StaticQueue_t cb;static uint8_t mem[4*sizeof(Msg)];for(unsigned h=0;h<46656;++h){Outbox o={xQueueCreateStatic(4,sizeof(Msg),mem,&cb),0,false,false};unsigned x=h,ids[4]={0},count=0;bool online=false,flight=false;uint32_t g=0;for(unsigned j=0;j<6;++j){unsigned op=x%6;x/=6;Msg m={j+1,(uint16_t)j};if(op==0){bool ok=count<4;CHECK((xQueueSend(o.q,&m,0)==pdPASS)==ok);if(ok)ids[count++]=m.id;}else if(op==1){CHECK(connect(&o)==!online);if(!online){online=true;++g;}}else if(op==2){disconnect(&o);online=false;flight=false;}else if(op==3){bool ok=online&&!flight&&count;CHECK(begin(&o,&m)==ok);if(ok){CHECK(m.id==ids[0]);flight=true;}}else if(op==4){bool ok=online&&flight&&count;CHECK(ack(&o,g,count?ids[0]:0)==ok);if(ok){for(unsigned k=1;k<count;++k)ids[k-1]=ids[k];--count;flight=false;}}else CHECK(!ack(&o,g-1,count?ids[0]:0));CHECK(o.online==online&&o.flight==flight&&o.generation==g&&uxQueueMessagesWaiting(o.q)==count);if(count){CHECK(xQueuePeek(o.q,&m,0)==pdPASS&&m.id==ids[0]);}++n;}}puts("279936 outbox states: PASS");CHECK(n==279936);}
