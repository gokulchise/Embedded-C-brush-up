#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef bool (*Read)(void *,uint16_t *);
bool read_retry(Read fn,void *ctx,unsigned attempts,uint16_t *out);
#endif
