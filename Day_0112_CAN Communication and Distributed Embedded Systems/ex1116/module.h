#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint16_t id;
    uint8_t len;
    uint8_t data[8];
}
Frame;
typedef struct
{
    bool seen;
    uint8_t seq;
    uint16_t raw;
    uint32_t stamp;
}
Node;
typedef struct
{
    Node nodes[3];
}
Service;
bool receive(Service *,Frame,uint32_t);
bool latest(const Service *,unsigned,uint32_t,uint16_t *);
#endif
