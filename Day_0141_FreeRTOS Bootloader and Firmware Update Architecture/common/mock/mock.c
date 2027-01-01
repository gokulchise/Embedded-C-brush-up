#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "event_groups.h"
#include <string.h>
static StaticTask_t current={"supervisor",3,eRunning,0,false};
static TickType_t ticks;
static TaskHandle_t resolve(TaskHandle_t t){return t?t:&current;}
TaskHandle_t xTaskCreateStatic(TaskFunction_t fn,const char *name,uint32_t depth,void *arg,UBaseType_t prio,StackType_t *stack,StaticTask_t *tcb)
{(void)arg;if(!fn||!name||!depth||!stack||!tcb)return NULL;*tcb=(StaticTask_t){name,prio,eReady,0,false};return tcb;}
TaskHandle_t xTaskGetCurrentTaskHandle(void){return &current;}
const char *pcTaskGetName(TaskHandle_t t){return resolve(t)->name;}
UBaseType_t uxTaskPriorityGet(TaskHandle_t t){return resolve(t)->priority;}
void vTaskPrioritySet(TaskHandle_t t,UBaseType_t p){resolve(t)->priority=p;}
void vTaskDelete(TaskHandle_t t){resolve(t)->state=eDeleted;}
void vTaskSuspend(TaskHandle_t t){resolve(t)->state=eSuspended;}
void vTaskResume(TaskHandle_t t){resolve(t)->state=eReady;}
eTaskState eTaskGetState(TaskHandle_t t){return resolve(t)->state;}
TickType_t xTaskGetTickCount(void){return ticks;}
void vTaskDelay(TickType_t n){ticks+=n;}
BaseType_t xTaskDelayUntil(TickType_t *phase,TickType_t period){TickType_t age=ticks-*phase;*phase+=period;if(age>=period)return pdFALSE;ticks+=period-age;return pdTRUE;}
UBaseType_t uxTaskGetStackHighWaterMark(TaskHandle_t t){(void)t;return 123;}
BaseType_t xTaskNotifyGive(TaskHandle_t t){++resolve(t)->notification;return pdPASS;}
uint32_t ulTaskNotifyTake(BaseType_t clear,TickType_t wait){(void)wait;uint32_t n=current.notification;if(n)current.notification=clear?0:n-1;return n;}
QueueHandle_t xQueueCreateStatic(UBaseType_t cap,UBaseType_t size,uint8_t *data,StaticQueue_t *q){*q=(StaticQueue_t){data,cap,size,0,0,0};return q;}
BaseType_t xQueueSend(QueueHandle_t q,const void *item,TickType_t wait){(void)wait;if(q->n==q->cap)return pdFAIL;memcpy(q->storage+((q->head+q->n)%q->cap)*q->size,item,q->size);++q->n;return pdPASS;}
BaseType_t xQueuePeek(QueueHandle_t q,void *item,TickType_t wait){(void)wait;if(!q->n)return pdFAIL;memcpy(item,q->storage+q->head*q->size,q->size);return pdPASS;}
BaseType_t xQueueReceive(QueueHandle_t q,void *item,TickType_t wait){if(!xQueuePeek(q,item,wait))return pdFAIL;q->head=(q->head+1)%q->cap;--q->n;return pdPASS;}
BaseType_t xQueueOverwrite(QueueHandle_t q,const void *item){if(q->cap!=1)return pdFAIL;memcpy(q->storage,item,q->size);q->n=1;return pdPASS;}
UBaseType_t uxQueueMessagesWaiting(QueueHandle_t q){return q->n;}
SemaphoreHandle_t xSemaphoreCreateCountingStatic(UBaseType_t max,UBaseType_t initial,StaticSemaphore_t *s){*s=(StaticSemaphore_t){.cap=max,.n=initial};return s;}
SemaphoreHandle_t xSemaphoreCreateBinaryStatic(StaticSemaphore_t *s){return xSemaphoreCreateCountingStatic(1,0,s);}
SemaphoreHandle_t xSemaphoreCreateMutexStatic(StaticSemaphore_t *s){return xSemaphoreCreateCountingStatic(1,1,s);}
SemaphoreHandle_t xSemaphoreCreateRecursiveMutexStatic(StaticSemaphore_t *s){return xSemaphoreCreateMutexStatic(s);}
BaseType_t xSemaphoreTake(SemaphoreHandle_t s,TickType_t wait){(void)wait;if(!s->n)return pdFALSE;--s->n;return pdTRUE;}
BaseType_t xSemaphoreGive(SemaphoreHandle_t s){if(s->n>=s->cap)return pdFALSE;++s->n;return pdTRUE;}
BaseType_t xSemaphoreTakeRecursive(SemaphoreHandle_t s,TickType_t wait){if(!s->depth&&!xSemaphoreTake(s,wait))return pdFALSE;++s->depth;return pdTRUE;}
BaseType_t xSemaphoreGiveRecursive(SemaphoreHandle_t s){if(!s->depth)return pdFALSE;--s->depth;return s->depth?pdTRUE:xSemaphoreGive(s);}
EventGroupHandle_t xEventGroupCreateStatic(StaticEventGroup_t *s){s->bits=0;return s;}
EventBits_t xEventGroupSetBits(EventGroupHandle_t g,EventBits_t b){g->bits|=b;return g->bits;}
EventBits_t xEventGroupGetBits(EventGroupHandle_t g){return g->bits;}
EventBits_t xEventGroupWaitBits(EventGroupHandle_t g,EventBits_t b,BaseType_t clear,BaseType_t all,TickType_t wait){(void)wait;EventBits_t v=g->bits;if(clear&&(all?(v&b)==b:(v&b)!=0))g->bits&=~b;return v;}

/* Restricted sequential operations only. No wakeups or scheduling are simulated. */
BaseType_t xTaskNotify(TaskHandle_t t,uint32_t v,eNotifyAction a)
{
    t=resolve(t);
    if(a==eSetValueWithoutOverwrite && t->pending)return pdFAIL;
    if(a==eSetBits)t->notification|=v;
    else if(a==eIncrement)++t->notification;
    else if(a==eSetValueWithOverwrite||a==eSetValueWithoutOverwrite)t->notification=v;
    t->pending=true;return pdPASS;
}
BaseType_t xTaskNotifyWait(uint32_t entry,uint32_t exit_bits,uint32_t *v,TickType_t wait)
{
    (void)wait;
    if(!current.pending)current.notification&=~entry;
    if(v)*v=current.notification;
    if(!current.pending)return pdFALSE;
    current.notification&=~exit_bits;current.pending=false;return pdTRUE;
}
BaseType_t xTaskNotifyFromISR(TaskHandle_t t,uint32_t v,eNotifyAction a,BaseType_t *w)
{(void)w;return xTaskNotify(t,v,a);}
void vTaskNotifyGiveFromISR(TaskHandle_t t,BaseType_t *w)
{(void)w;(void)xTaskNotifyGive(t);}
BaseType_t xQueueSendFromISR(QueueHandle_t q,const void *v,BaseType_t *w)
{(void)w;return xQueueSend(q,v,0);}
BaseType_t xSemaphoreGiveFromISR(SemaphoreHandle_t s,BaseType_t *w)
{(void)w;return xSemaphoreGive(s);}
#include "stream_buffer.h"
StreamBufferHandle_t xStreamBufferCreateStatic(size_t n,size_t trigger,uint8_t *data,StaticStreamBuffer_t *s)
{if(n<2||!trigger||trigger>=n)return NULL;*s=(StaticStreamBuffer_t){data,n-1,0,0};return s;}
size_t xStreamBufferSendFromISR(StreamBufferHandle_t s,const void *data,size_t n,BaseType_t *w)
{
    (void)w;const uint8_t *a=data;size_t i=0;
    while(i<n && s->n<s->cap){s->data[(s->head+s->n)%s->cap]=a[i++];++s->n;}return i;
}
size_t xStreamBufferReceive(StreamBufferHandle_t s,void *data,size_t n,TickType_t wait)
{
    (void)wait;uint8_t *a=data;size_t i=0;
    while(i<n && s->n){a[i++]=s->data[s->head];s->head=(s->head+1)%s->cap;--s->n;}return i;
}
