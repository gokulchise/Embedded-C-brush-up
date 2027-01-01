#include "module.h"
#include "demo.h"

typedef enum {FREE,PRODUCER,QUEUED,CONSUMER} State;
typedef struct {State state;uint32_t gen;} Buffer;
static bool take(Buffer *b,uint32_t *t){if(b->state!=FREE||b->gen==UINT32_MAX)return false;*t=++b->gen;b->state=PRODUCER;return true;}
static bool move(Buffer *b,uint32_t t,State from,State to){if(t!=b->gen||b->state!=from)return false;if(!((from==PRODUCER&&to==QUEUED)||(from==QUEUED&&to==CONSUMER)||(from==CONSUMER&&to==FREE)))return false;b->state=to;return true;}

void run_demo(void)
{
Buffer b={0};uint32_t t=0;for(unsigned i=0;i<1000;++i){CHECK(take(&b,&t)&&t==i+1);CHECK(!take(&b,&t));CHECK(!move(&b,t-1,PRODUCER,QUEUED));CHECK(!move(&b,t,PRODUCER,FREE));CHECK(move(&b,t,PRODUCER,QUEUED));CHECK(move(&b,t,QUEUED,CONSUMER));CHECK(move(&b,t,CONSUMER,FREE));CHECK(!move(&b,t,CONSUMER,FREE));}b.gen=UINT32_MAX;CHECK(!take(&b,&t));puts("1000 buffer ownership cycles; exhaustion: PASS");
}
