#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint8_t used; uint8_t data[8][16]; } Pool;
bool take(Pool *p,unsigned *id);
bool release(Pool *p,unsigned id);
#endif
