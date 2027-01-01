#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef enum
{
    READY, OFF, RECOVERED
}
State;
typedef struct
{
    State state;
    uint32_t stamp;
}
Bus;
void trip(Bus *,uint32_t);
bool recover(Bus *,uint32_t,bool);
bool enable(Bus *);
#endif
