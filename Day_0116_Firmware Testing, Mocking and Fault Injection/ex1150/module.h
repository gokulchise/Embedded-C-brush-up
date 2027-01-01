#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*Acquire)(void *,unsigned);
typedef void (*Release)(void *,unsigned);
bool initialize(Acquire acquire,Release release,void *ctx);
#endif
