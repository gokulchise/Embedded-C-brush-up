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
    Frame a[4];
    size_t n;
}
Queue;
bool post(Queue *,Frame);
bool pop(Queue *,Frame *);
#endif
