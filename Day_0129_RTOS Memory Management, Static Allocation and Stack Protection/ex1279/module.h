#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint8_t low[4],stack[64],high[4];
}
Stack;
void init(Stack *s);
bool intact(const Stack *s);
#endif
