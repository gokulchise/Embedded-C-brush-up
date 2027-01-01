#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*Init)(void *,unsigned);
typedef void (*Deinit)(void *,unsigned);
bool startup(Init init,Deinit deinit,void *ctx);
#endif
