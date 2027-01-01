#ifndef EX1045_MODULE_H
#define EX1045_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef bool (*Read)(void *,uint16_t *);
typedef enum { PENDING, DONE, FAILED } State;
typedef struct { unsigned attempts; State state; uint16_t raw; } Retry;
State step(Retry *r,Read f,void *ctx);
#endif
