#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint16_t regs[4];
}
Server;
uint16_t crc(const uint8_t *,size_t);
size_t handle(Server *,const uint8_t *,size_t,uint8_t out[13]);
#endif
