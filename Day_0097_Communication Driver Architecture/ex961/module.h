#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*Configure)(void *, unsigned, uint32_t);
typedef struct { bool owned; unsigned device; uint32_t gen; } Lease;
bool claim(Lease *s,unsigned dev,unsigned mode,uint32_t hz,Configure f,void *ctx,uint32_t *token);
bool release(Lease *s,unsigned dev,uint32_t token);

#endif
