#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint16_t low,high,period; } Config;
bool apply(Config *c,Config next,bool stopped);
#endif
