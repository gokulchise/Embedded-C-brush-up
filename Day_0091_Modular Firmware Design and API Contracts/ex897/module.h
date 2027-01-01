#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef enum { OK, INVALID, RANGE } Status;
Status convert(uint16_t raw, uint16_t *out);
#endif
