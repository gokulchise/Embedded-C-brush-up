#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef uint32_t (*Now)(void *);
typedef bool (*Read)(void *,uint16_t *);
typedef struct { Now now; Read read; void *ctx; } Hal;
typedef enum { IDLE, SAMPLE_OK, SAMPLE_ERROR } Result;
typedef struct { Hal hal; uint32_t period,last,stamp; uint16_t raw; uint8_t failures; bool valid; } Service;
bool init(Service *s,Hal hal,uint32_t period);
Result step(Service *s);
bool latest(const Service *s,uint32_t max_age,uint16_t *out);
#endif
