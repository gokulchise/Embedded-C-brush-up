#ifndef EX1064_MODULE_H
#define EX1064_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef bool (*Write)(void *,uint16_t);
typedef struct { uint16_t limit,applied; Write write; void *ctx; } Pwm;
bool set(Pwm *p,uint16_t request);
#endif
