#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { unsigned remaining[3]; uint32_t missed[3],ran[3],idle; uint32_t tick; } Kernel;
int tick(Kernel *k);
#endif
