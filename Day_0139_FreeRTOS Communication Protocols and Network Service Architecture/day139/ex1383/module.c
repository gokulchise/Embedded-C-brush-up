#include "module.h"
#include "demo.h"

typedef enum {WAIT,SEND_PING,DISCONNECT} Action;
typedef struct {uint32_t last,ping;bool awaiting;} Keep;
static Action poll(const Keep *k,uint32_t now){if(k->awaiting)return now-k->ping>=5?DISCONNECT:WAIT;return now-k->last>=10?SEND_PING:WAIT;}
static bool sent_ping(Keep *k,uint32_t now,bool confirmed){if(!confirmed||poll(k,now)!=SEND_PING)return false;k->last=now;k->ping=now;k->awaiting=true;return true;}
static bool pong(Keep *k,uint32_t now){if(!k->awaiting||poll(k,now)==DISCONNECT)return false;k->awaiting=false;return true;}
void run_demo(void){unsigned n=0;for(unsigned d=0;d<32;++d)for(unsigned p=0;p<32;++p)for(unsigned a=0;a<2;++a){uint32_t now=2;Keep k={now-d,now-p,a!=0};Action ref=a?(p>=5?DISCONNECT:WAIT):(d>=10?SEND_PING:WAIT);CHECK(poll(&k,now)==ref);++n;}Keep k={0};CHECK(!sent_ping(&k,10,false)&&!k.awaiting);CHECK(sent_ping(&k,10,true)&&k.awaiting);Keep expired=k;CHECK(!pong(&expired,15));CHECK(pong(&k,14)&&!k.awaiting);printf("%u keepalive decisions; confirmed send and response: PASS\n",n);}
