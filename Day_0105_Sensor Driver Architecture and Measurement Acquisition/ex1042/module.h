#ifndef EX1042_MODULE_H
#define EX1042_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef bool (*Read)(void *,unsigned,uint16_t *);
typedef struct { uint16_t raw[4]; } Scan;
bool scan(Read f,void *ctx,Scan *out);
#endif
