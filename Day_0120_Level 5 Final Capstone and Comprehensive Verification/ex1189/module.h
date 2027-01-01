#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint8_t op,arg; } Command;
bool decode(const uint8_t *a,size_t n,Command *out);
#endif
