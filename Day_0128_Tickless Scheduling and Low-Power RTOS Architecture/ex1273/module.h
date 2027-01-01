#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint32_t stamp;
    uint64_t total[3];
    unsigned mode;
}
Residency;
bool transition(Residency *r,uint32_t now,unsigned mode);
#endif
