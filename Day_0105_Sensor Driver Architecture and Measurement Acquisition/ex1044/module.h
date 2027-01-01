#ifndef EX1044_MODULE_H
#define EX1044_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct {uint8_t seq;bool valid;uint32_t missed;} Tracker;
bool accept(Tracker *t,uint8_t seq);
#endif
