#ifndef MOCK_TASK_H
#define MOCK_TASK_H
#include "FreeRTOS.h"
typedef enum {eRunning,eReady,eBlocked,eSuspended,eDeleted,eInvalid} eTaskState;
typedef void (*TaskFunction_t)(void *);
typedef struct {const char *name;UBaseType_t priority; eTaskState state;uint32_t notification; bool pending;} StaticTask_t;
typedef StaticTask_t *TaskHandle_t;
TaskHandle_t xTaskCreateStatic(TaskFunction_t fn,const char *name,uint32_t depth,void *arg,UBaseType_t prio,StackType_t *stack,StaticTask_t *tcb);
TaskHandle_t xTaskGetCurrentTaskHandle(void);
const char *pcTaskGetName(TaskHandle_t t);
UBaseType_t uxTaskPriorityGet(TaskHandle_t t);
void vTaskPrioritySet(TaskHandle_t t,UBaseType_t p);
void vTaskDelete(TaskHandle_t t);
void vTaskSuspend(TaskHandle_t t);
void vTaskResume(TaskHandle_t t);
eTaskState eTaskGetState(TaskHandle_t t);
TickType_t xTaskGetTickCount(void);
void vTaskDelay(TickType_t n);
BaseType_t xTaskDelayUntil(TickType_t *phase,TickType_t period);
UBaseType_t uxTaskGetStackHighWaterMark(TaskHandle_t t);
BaseType_t xTaskNotifyGive(TaskHandle_t t);
uint32_t ulTaskNotifyTake(BaseType_t clear,TickType_t wait);
typedef enum {eNoAction,eSetBits,eIncrement,eSetValueWithOverwrite,eSetValueWithoutOverwrite} eNotifyAction;
BaseType_t xTaskNotify(TaskHandle_t t,uint32_t v,eNotifyAction a);
BaseType_t xTaskNotifyWait(uint32_t entry,uint32_t exit_bits,uint32_t *v,TickType_t wait);
BaseType_t xTaskNotifyFromISR(TaskHandle_t t,uint32_t v,eNotifyAction a,BaseType_t *w);
void vTaskNotifyGiveFromISR(TaskHandle_t t,BaseType_t *w);
typedef struct {TaskHandle_t xHandle; const char *pcTaskName; UBaseType_t uxCurrentPriority; eTaskState eCurrentState;} TaskStatus_t;
void vTaskGetInfo(TaskHandle_t,TaskStatus_t *,BaseType_t,eTaskState);
#endif
