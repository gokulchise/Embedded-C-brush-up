#ifndef EX1040_MODULE_H
#define EX1040_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef bool (*Read)(void *,uint16_t *);
typedef struct { uint16_t raw; bool valid; } Cache;
typedef enum { IDLE, OK, ERROR } Status;
Status acquire(Cache *c,bool ready,Read f,void *ctx);
#endif
