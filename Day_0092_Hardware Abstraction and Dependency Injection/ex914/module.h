#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef uint32_t (*Read)(void *);
typedef void (*Write)(void *,uint32_t);
typedef struct { Read read; Write write; void *ctx; } Reg;
void modify(const Reg *r,uint32_t mask,uint32_t value);
#endif
