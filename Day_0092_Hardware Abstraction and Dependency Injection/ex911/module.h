#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef size_t (*Write)(void *,const uint8_t *,size_t);
typedef struct { Write write; void *ctx; } Uart;
typedef enum { TX_DONE,TX_PENDING,TX_ERROR } Tx;
Tx send_step(const Uart *u,const uint8_t *a,size_t n,size_t *offset);
#endif
