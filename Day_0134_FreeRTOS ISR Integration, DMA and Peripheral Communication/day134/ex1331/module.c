#include "module.h"
#include "demo.h"

BaseType_t defer_event(EventGroupHandle_t g,EventBits_t bits,BaseType_t *woken)
{
    return xEventGroupSetBitsFromISR(g,bits,woken);
}
void run_demo(void){puts("Connect defer_event to a real ISR; verify daemon queue saturation and delayed publication on target.");}
