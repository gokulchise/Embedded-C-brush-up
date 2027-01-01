#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef enum
{
    WAIT,ACQUIRED,TIMEOUT,INVALID
}
Result;
typedef struct
{
    bool credit,waiting;
    uint32_t stamp,duration;
}
Sem;
Result begin(Sem *s,uint32_t now,uint32_t duration);
Result poll(Sem *s,uint32_t now);
void give(Sem *s);
#endif
