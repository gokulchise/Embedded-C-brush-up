#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*Read)(void *,unsigned,uint16_t *);
typedef struct { uint16_t a,b; uint32_t rev; } Snapshot;
bool capture(Snapshot *s,Read read,void *ctx);
#endif
