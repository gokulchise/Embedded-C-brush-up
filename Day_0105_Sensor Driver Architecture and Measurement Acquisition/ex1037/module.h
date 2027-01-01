#ifndef EX1037_MODULE_H
#define EX1037_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef bool (*Read)(void *, uint8_t, uint8_t *);
typedef enum { OK, IO, WRONG, INVALID } Status;
Status probe(Read f, void *ctx, uint8_t expected);
#endif
