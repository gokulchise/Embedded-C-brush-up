#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef void (*Handler)(void *,unsigned,unsigned);
typedef struct { unsigned mask[4]; } Router;
bool route(const Router *r,unsigned event,Handler h,void *ctx);
#endif
