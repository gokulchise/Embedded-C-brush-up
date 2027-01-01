#ifndef MOCK_QUEUE_H
#define MOCK_QUEUE_H
#include "FreeRTOS.h"
typedef struct {uint8_t *storage; unsigned cap,size,head,n,depth;} StaticQueue_t;
typedef StaticQueue_t *QueueHandle_t;
QueueHandle_t xQueueCreateStatic(UBaseType_t cap,UBaseType_t size,uint8_t *data,StaticQueue_t *q);
BaseType_t xQueueSend(QueueHandle_t q,const void *item,TickType_t wait);
BaseType_t xQueueReceive(QueueHandle_t q,void *item,TickType_t wait);
BaseType_t xQueuePeek(QueueHandle_t q,void *item,TickType_t wait);
BaseType_t xQueueOverwrite(QueueHandle_t q,const void *item);
UBaseType_t uxQueueMessagesWaiting(QueueHandle_t q);
BaseType_t xQueueSendFromISR(QueueHandle_t q,const void *v,BaseType_t *w);
#endif
