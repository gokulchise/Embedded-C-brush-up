#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdatomic.h>
#include <threads.h>
#include <limits.h>
typedef struct
{
    uint32_t stamp;
    bool valid;
} Capture;
bool edge(Capture *c,uint32_t now,uint32_t *delta);
#endif
