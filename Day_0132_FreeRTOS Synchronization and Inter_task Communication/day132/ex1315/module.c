#include "module.h"
#include "demo.h"

void run_demo(void)
{
    static StaticEventGroup_t cb;
    EventGroupHandle_t g=xEventGroupCreateStatic(&cb);CHECK(g!=NULL);
    (void)xEventGroupSetBits(g,1);
    CHECK((xEventGroupWaitBits(g,3,pdFALSE,pdTRUE,0)&3)==1);
    CHECK((xEventGroupWaitBits(g,3,pdFALSE,pdFALSE,0)&3)==1);
    (void)xEventGroupSetBits(g,2);
    CHECK((xEventGroupWaitBits(g,3,pdTRUE,pdTRUE,0)&3)==3);
    CHECK((xEventGroupGetBits(g)&3)==0);
    puts("ANY/ALL and clear-on-exit checked");
}
