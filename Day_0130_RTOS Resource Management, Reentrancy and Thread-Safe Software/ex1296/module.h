#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <threads.h>
typedef struct
{
    uint16_t raw,mv,gain;
    uint32_t revision;
    bool valid;
}
Reading;
typedef struct
{
    mtx_t lock;
    Reading r;
}
Service;
bool init(Service *s);
bool configure(Service *s,uint32_t expected,uint16_t gain);
bool publish(Service *s,uint16_t raw);
bool snapshot(Service *s,Reading *out);
#endif
