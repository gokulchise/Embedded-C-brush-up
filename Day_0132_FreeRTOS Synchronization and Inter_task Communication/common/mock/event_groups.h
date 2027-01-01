#ifndef MOCK_EVENTS_H
#define MOCK_EVENTS_H
#include "FreeRTOS.h"
typedef uint32_t EventBits_t;
typedef struct {EventBits_t bits;} StaticEventGroup_t;
typedef StaticEventGroup_t *EventGroupHandle_t;
EventGroupHandle_t xEventGroupCreateStatic(StaticEventGroup_t *s);
EventBits_t xEventGroupSetBits(EventGroupHandle_t g,EventBits_t b);
EventBits_t xEventGroupGetBits(EventGroupHandle_t g);
EventBits_t xEventGroupWaitBits(EventGroupHandle_t g,EventBits_t b,BaseType_t clear,BaseType_t all,TickType_t wait);
#endif
