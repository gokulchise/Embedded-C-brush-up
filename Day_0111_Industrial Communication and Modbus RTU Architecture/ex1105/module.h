#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef enum
{
    IDLE, WAIT, DONE, TIMEOUT
}
State;
typedef struct
{
    State state;
    uint32_t stamp;
    uint8_t unit,fn;
}
Client;
bool start(Client *,uint32_t,uint8_t,uint8_t);
State poll(Client *,uint32_t,bool,uint8_t,uint8_t);
#endif
