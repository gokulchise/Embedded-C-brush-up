#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*Apply)(void *,uint8_t,uint16_t *);
typedef enum { NEW, REPLAY, CONFLICT, FAILURE } Status;
typedef struct { bool valid; uint8_t seq,arg; uint16_t response; } Cache;
Status command(Cache *c,uint8_t seq,uint8_t arg,Apply f,void *ctx,uint16_t *out);

#endif
