#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdatomic.h>
#include <threads.h>
#include <limits.h>
enum
{
    CAP=8
};
typedef struct
{
    uint16_t a[CAP];
    atomic_uint head,tail;
} Ring;
bool push(Ring *r,uint16_t v);
bool pop(Ring *r,uint16_t *out);
typedef struct
{
    Ring rx;
    atomic_uint dropped;
    uint64_t sum;
    uint64_t count;
} Uart;
bool receive(Uart *u,uint8_t byte);
size_t service(Uart *u,size_t budget);
#endif
