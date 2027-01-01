#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*Write)(void *,uint16_t);
typedef struct { bool known,locked; uint16_t confirmed; } Output;
bool apply(Output *s,uint16_t duty,Write write,void *ctx);
bool reconcile(Output *s,Write write,void *ctx);
#endif
