#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef enum
{
    DATA,EMPTY,CLOSED,INVALID
}
Result;
typedef struct
{
    bool full,closed;
    uint16_t value;
}
Box;
bool send(Box *b,uint16_t v);
void close_box(Box *b);
Result receive(Box *b,uint16_t *out);
#endif
