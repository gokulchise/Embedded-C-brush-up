#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    bool armed;
    uint32_t stamp,delay;
}
Timer;
bool earliest(const Timer t[3],uint32_t now,uint32_t *out);
#endif
