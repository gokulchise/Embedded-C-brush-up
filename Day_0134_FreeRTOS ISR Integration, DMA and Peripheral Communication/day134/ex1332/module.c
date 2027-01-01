#include "module.h"
#include "demo.h"
#include "timers.h"

BaseType_t retrigger(TimerHandle_t t,BaseType_t *woken)
{
    return xTimerResetFromISR(t,woken);
}
void run_demo(void){puts("Connect retrigger to physical receive ISR; test daemon queue admission on target.");}
