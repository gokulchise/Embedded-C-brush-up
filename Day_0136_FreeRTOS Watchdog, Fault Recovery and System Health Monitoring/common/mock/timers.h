#ifndef MOCK_TIMERS_H
#define MOCK_TIMERS_H
#include "FreeRTOS.h"
typedef struct {unsigned unused;} StaticTimer_t;
typedef StaticTimer_t *TimerHandle_t;
typedef void (*TimerCallbackFunction_t)(TimerHandle_t);
typedef void (*PendedFunction_t)(void *,uint32_t);
TimerHandle_t xTimerCreateStatic(const char *,TickType_t,BaseType_t,void *,TimerCallbackFunction_t,StaticTimer_t *);
BaseType_t xTimerStart(TimerHandle_t,TickType_t);
BaseType_t xTimerStop(TimerHandle_t,TickType_t);
BaseType_t xTimerReset(TimerHandle_t,TickType_t);
BaseType_t xTimerChangePeriod(TimerHandle_t,TickType_t,TickType_t);
BaseType_t xTimerDelete(TimerHandle_t,TickType_t);
BaseType_t xTimerResetFromISR(TimerHandle_t,BaseType_t *);
BaseType_t xTimerPendFunctionCall(PendedFunction_t,void *,uint32_t,TickType_t);
void *pvTimerGetTimerID(TimerHandle_t);
#endif
