#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { unsigned failures; } Retry;
uint32_t failed(Retry *r);
void connected(Retry *r);
#endif
