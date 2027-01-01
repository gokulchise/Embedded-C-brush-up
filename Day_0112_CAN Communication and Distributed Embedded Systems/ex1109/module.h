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
bool encode(uint8_t seq,uint16_t raw,Frame *out);
bool decode(Frame f,uint8_t *seq,uint16_t *raw);
#endif
