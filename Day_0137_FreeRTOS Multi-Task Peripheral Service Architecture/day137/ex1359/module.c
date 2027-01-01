#include "module.h"
#include "demo.h"

typedef struct {uint32_t id;bool active;} Client;
static bool begin(Client *c){if(c->active||c->id==UINT32_MAX)return false;++c->id;c->active=true;return true;}
static bool finish(Client *c,uint32_t id){if(!c->active||id!=c->id)return false;c->active=false;return true;}
void run_demo(void)
{
    Client c={0};for(unsigned i=0;i<10000;++i){CHECK(begin(&c));CHECK(!begin(&c));CHECK(!finish(&c,c.id-1));CHECK(finish(&c,c.id));CHECK(!finish(&c,c.id));}
    c.id=UINT32_MAX;CHECK(!begin(&c));puts("10000 correlated transactions; exhaustion: PASS");
}
