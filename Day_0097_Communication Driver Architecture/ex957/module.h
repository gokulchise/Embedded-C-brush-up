#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef int (*Write)(void *, const uint8_t *, size_t);
typedef enum { PENDING, DONE, ERROR } Status;
typedef struct { const uint8_t *data; size_t n, offset; } Tx;
Status tx_step(Tx *t, size_t budget, Write f, void *ctx);

#endif
