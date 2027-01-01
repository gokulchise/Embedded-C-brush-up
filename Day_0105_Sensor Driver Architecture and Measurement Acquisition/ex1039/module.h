#ifndef EX1039_MODULE_H
#define EX1039_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef bool (*Read)(void *, uint8_t *);
typedef bool (*Write)(void *, uint8_t);
bool configure(Read r, Write w, void *ctx, uint8_t mask, uint8_t value);
#endif
