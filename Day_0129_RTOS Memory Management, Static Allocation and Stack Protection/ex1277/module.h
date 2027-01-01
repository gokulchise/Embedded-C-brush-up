#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    _Alignas(16) uint8_t bytes[128];
    size_t used;
}
Arena;
bool reserve(Arena *a,size_t n,size_t align,size_t *offset);
#endif
