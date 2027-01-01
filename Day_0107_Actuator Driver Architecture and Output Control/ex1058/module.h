#ifndef EX1058_MODULE_H
#define EX1058_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef bool (*Write)(void *,uint8_t);
typedef struct { uint8_t value; Write write; void *ctx; } Bank;
bool update(Bank *b,uint8_t mask,uint8_t value);
#endif
