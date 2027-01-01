#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef bool (*Read)(void *,unsigned,uint16_t *);
typedef struct { Read read; void *ctx; } Adc;
bool adc_read(const Adc *a,unsigned channel,uint16_t *out);
#endif
