#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { bool valid; uint16_t gen; unsigned slot; } Meta;
int recover(const Meta m[2]);
#endif
