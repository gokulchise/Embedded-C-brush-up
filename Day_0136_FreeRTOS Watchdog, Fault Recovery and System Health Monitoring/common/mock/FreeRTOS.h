/* Deliberately restricted test double: no scheduler, no threads, no ISR support. */
#ifndef MOCK_FREERTOS_H
#define MOCK_FREERTOS_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef int BaseType_t;
typedef unsigned UBaseType_t;
typedef uint32_t TickType_t;
typedef uintptr_t StackType_t;
#define pdTRUE 1
#define pdFALSE 0
#define pdPASS 1
#define pdFAIL 0
#define configTICK_RATE_HZ 1000U
#define portMAX_DELAY UINT32_MAX
#endif
