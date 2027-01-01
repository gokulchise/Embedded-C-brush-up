#include "module.h"
#include "demo.h"

typedef struct {uint16_t gain;uint32_t revision;} Config;
static Config config={1000,0};
static StaticSemaphore_t cb;
static SemaphoreHandle_t lock;
static bool update(uint16_t gain)
{
    if(!gain||gain>1000||xSemaphoreTake(lock,10)!=pdTRUE) return false;
    bool ok=config.revision!=UINT32_MAX;
    if(ok){config.gain=gain;++config.revision;}
    CHECK(xSemaphoreGive(lock)==pdTRUE);
    return ok;
}
static Config snapshot(void)
{
    CHECK(xSemaphoreTake(lock,10)==pdTRUE);
    Config c=config;
    CHECK(xSemaphoreGive(lock)==pdTRUE);
    return c;
}
void run_demo(void)
{
    lock=xSemaphoreCreateMutexStatic(&cb);CHECK(lock!=NULL);
    CHECK(update(800));CHECK(!update(0));
    Config c=snapshot();CHECK(c.gain==800&&c.revision==1);
    puts("Coherent configuration: gain=800 revision=1");
}
