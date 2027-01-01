#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { unsigned version; size_t size; uint16_t period; } Request;
bool apply(unsigned version,size_t size,const Request *r,uint16_t *period);
#endif
