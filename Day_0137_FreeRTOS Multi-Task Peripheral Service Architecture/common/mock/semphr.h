#ifndef MOCK_SEMPHR_H
#define MOCK_SEMPHR_H
#include "queue.h"
typedef StaticQueue_t StaticSemaphore_t;
typedef QueueHandle_t SemaphoreHandle_t;
SemaphoreHandle_t xSemaphoreCreateBinaryStatic(StaticSemaphore_t *s);
SemaphoreHandle_t xSemaphoreCreateCountingStatic(UBaseType_t max,UBaseType_t initial,StaticSemaphore_t *s);
SemaphoreHandle_t xSemaphoreCreateMutexStatic(StaticSemaphore_t *s);
SemaphoreHandle_t xSemaphoreCreateRecursiveMutexStatic(StaticSemaphore_t *s);
BaseType_t xSemaphoreTake(SemaphoreHandle_t s,TickType_t wait);
BaseType_t xSemaphoreGive(SemaphoreHandle_t s);
BaseType_t xSemaphoreTakeRecursive(SemaphoreHandle_t s,TickType_t wait);
BaseType_t xSemaphoreGiveRecursive(SemaphoreHandle_t s);
BaseType_t xSemaphoreGiveFromISR(SemaphoreHandle_t s,BaseType_t *w);
#endif
